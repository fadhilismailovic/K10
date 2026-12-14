#include <iostream>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>
#include <sstream>

struct Record {
    std::string id;
    std::string nama;
    double stok;       // kg
    double minimum;    // kg
    double sisaHari;   // hari
    double kebutuhan;  // kg
    double tersedia;   // kg
    int penerima;      // orang
    int urgensiLevel;  // 0-4
};

static std::string makeId(int n) {
    std::ostringstream oss;
    oss << "K10-" << std::setw(3) << std::setfill('0') << n;
    return oss.str();
}

int main(int argc, char* argv[]) {
    std::string outPath = "data/dataset_synthetic.csv";
    unsigned int seed = 42;
    if (argc >= 2) outPath = argv[1];
    if (argc >= 3) seed = static_cast<unsigned int>(std::stoul(argv[2]));

    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> distStok(20.0, 500.0);
    std::uniform_real_distribution<double> distMinFactor(0.3, 1.5); // minimum relative to stok
    std::uniform_real_distribution<double> distSisa(1.0, 60.0);
    std::uniform_int_distribution<int> distPenerima(20, 500);
    std::uniform_real_distribution<double> distKebutuhanPerOrang(0.5, 2.5); // kg per orang
    std::uniform_real_distribution<double> distTersediaFactor(0.2, 1.3); // tersedia relative to kebutuhan
    std::uniform_int_distribution<int> distUrgensi(0, 4);
    std::uniform_real_distribution<double> distNoise(0.9, 1.1);

    // Names for fictional distribution points
    std::vector<std::string> namaDasar = {
        "Pos Pangan", "Gudang Pangan", "Lumbung Pangan", "Dapur Umum", "Titik Distribusi"
    };
    std::vector<std::string> wilayah = {
        "Mawar","Melati","Kenanga","Anggrek","Cempaka","Dahlia","Flamboyan","Teratai",
        "Seruni","Kamboja","Bougenville","Asoka","Kemuning","Alamanda","Gardenia","Sakura",
        "Tulip","Lavender","Azalea","Edelweiss","Raflesia","Begonia","Aster","Krisan",
        "Anyelir","Heliconia","Jasmine","Lotus","Magnolia","Zinnia"
    };

    const int N = 30;
    std::vector<Record> records;
    records.reserve(N);

    for (int i = 1; i <= N; ++i) {
        Record r;
        r.id = makeId(i);
        r.nama = namaDasar[(i - 1) % namaDasar.size()] + " " + wilayah[(i - 1) % wilayah.size()];
        // Build related variables with a plausible scenario (not independent, not empirically claimed)
        r.stok = std::round(distStok(rng) * 10.0) / 10.0; // 1 decimal kg
        double minRaw = r.stok * distMinFactor(rng);
        r.minimum = std::round(minRaw * 10.0) / 10.0;
        if (r.minimum < 10.0) r.minimum = 10.0; // ensure positive minimum
        r.sisaHari = std::round(distSisa(rng) * 10.0) / 10.0;

        r.penerima = distPenerima(rng);
        double kebutuhanRaw = r.penerima * distKebutuhanPerOrang(rng) * distNoise(rng);
        r.kebutuhan = std::round(kebutuhanRaw * 10.0) / 10.0;
        if (r.kebutuhan < 10.0) r.kebutuhan = 10.0;

        // tersedia related to stok but can differ; represents available stock for distribution
        double tersediaRaw = std::min(r.stok, r.kebutuhan * distTersediaFactor(rng));
        r.tersedia = std::round(tersediaRaw * 10.0) / 10.0;
        if (r.tersedia < 0.0) r.tersedia = 0.0;

        // urgency level influenced by deficit and shelf life (probabilistic, not deterministic)
        double defisit = r.kebutuhan - r.tersedia;
        if (defisit < 0.0) defisit = 0.0;
        double defisitRatio = (r.kebutuhan > 0.0) ? (defisit / r.kebutuhan) : 0.0;
        // base score from deficit ratio and shelf life
        double urgencyScore = defisitRatio * 0.7 + (1.0 - std::min(r.sisaHari, 60.0) / 60.0) * 0.3;
        // add small noise via rng then map to 0-4
        double noisy = urgencyScore + std::uniform_real_distribution<double>(-0.1, 0.1)(rng);
        int level = static_cast<int>(std::round(noisy * 4.0));
        if (level < 0) level = 0;
        if (level > 4) level = 4;
        // ensure some variety: sometimes override with rng but keep mild relation
        if (std::uniform_real_distribution<double>(0.0, 1.0)(rng) < 0.15) {
            level = distUrgensi(rng);
        }
        r.urgensiLevel = level;

        records.push_back(r);
    }

    // Ensure some edge-case variety within valid range:
    // make a few low-stock/high-urgency, a few high-stock/low-urgency cases (adjust existing)
    // Index 0: very low stock relative to min, short shelf life
    records[0].stok = 25.0; records[0].minimum = 100.0; records[0].sisaHari = 2.0;
    records[0].kebutuhan = 200.0; records[0].tersedia = 20.0; records[0].penerima = 180; records[0].urgensiLevel = 4;
    // Index 1: high stock, long shelf life
    records[1].stok = 480.0; records[1].minimum = 120.0; records[1].sisaHari = 55.0;
    records[1].kebutuhan = 150.0; records[1].tersedia = 150.0; records[1].penerima = 60; records[1].urgensiLevel = 0;
    // Index 2: zero deficit but low stock
    records[2].stok = 30.0; records[2].minimum = 80.0; records[2].sisaHari = 5.0;
    records[2].kebutuhan = 50.0; records[2].tersedia = 50.0; records[2].penerima = 40; records[2].urgensiLevel = 3;
    // Index 3: large recipients
    records[3].penerima = 500; records[3].kebutuhan = 900.0; records[3].tersedia = 200.0; records[3].urgensiLevel = 4;
    // Index 4: boundary min==stok
    records[4].stok = 100.0; records[4].minimum = 100.0; records[4].sisaHari = 10.0;
    // Recompute/ensure no negatives and minimum>0
    for (auto &r : records) {
        if (r.minimum <= 0.0) r.minimum = 10.0;
        if (r.stok < 0.0) r.stok = 0.0;
        if (r.sisaHari < 0.0) r.sisaHari = 0.0;
        if (r.kebutuhan < 0.0) r.kebutuhan = 0.0;
        if (r.tersedia < 0.0) r.tersedia = 0.0;
        if (r.tersedia > r.stok) r.tersedia = r.stok; // cannot distribute more than stock
        if (r.penerima < 0) r.penerima = 0;
        if (r.urgensiLevel < 0) r.urgensiLevel = 0;
        if (r.urgensiLevel > 4) r.urgensiLevel = 4;
    }

    std::ofstream out(outPath);
    if (!out) {
        std::cerr << "Gagal membuka file output: " << outPath << std::endl;
        return 1;
    }
    out << std::fixed << std::setprecision(2);
    out << "id,nama,stok_kg,minimum_kg,sisa_hari,kebutuhan_kg,tersedia_kg,penerima_orang,urgensi_level,status,data_origin,seed\n";
    for (const auto &r : records) {
        out << r.id << ","
            << r.nama << ","
            << r.stok << ","
            << r.minimum << ","
            << r.sisaHari << ","
            << r.kebutuhan << ","
            << r.tersedia << ","
            << r.penerima << ","
            << r.urgensiLevel << ","
            << "VALID" << ","
            << "SYNTHETIC" << ","
            << seed << "\n";
    }
    out.close();

    std::cout << "OK: generated " << records.size() << " records to " << outPath << " (seed=" << seed << ")" << std::endl;
    return 0;
}
