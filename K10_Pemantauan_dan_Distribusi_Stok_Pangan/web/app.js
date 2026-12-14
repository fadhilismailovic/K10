/* K10 Demo Web - logic mirrors C++17 implementation (simulasi UAS, data sintetis) */
let originalData = [];
let records = [];
let undoStack = []; // LIFO of actions {type,before,after}

const $ = (id) => document.getElementById(id);
const statusMsg = (msg) => { $('statusMsg').textContent = msg; };

function clone(obj){ return JSON.parse(JSON.stringify(obj)); }

function computeDerived(c){
  c.minimum = num(c.minimum);
  c.stok = num(c.stok);
  c.sisa_hari = num(c.sisa_hari);
  c.kebutuhan = num(c.kebutuhan);
  c.tersedia = num(c.tersedia);
  c.penerima = intv(c.penerima);
  c.urgensi_level = intv(c.urgensi_level);
  c.rasio = (c.minimum > 0) ? (c.stok / c.minimum) : 0;
  c.defisit = c.kebutuhan - c.tersedia;
  if (c.defisit < 0) c.defisit = 0;
}

function num(v){
  if (v === '' || v === null || v === undefined) return NaN;
  const n = Number(v);
  return Number.isFinite(n) ? n : NaN;
}
function intv(v){
  if (v === '' || v === null || v === undefined) return NaN;
  const n = Number(v);
  if (!Number.isFinite(n) || !Number.isInteger(n)) return NaN;
  return n;
}
function isMissing(v){
  return v === '' || v === null || v === undefined || (typeof v === 'string' && v.trim()==='');
}

function validateRecord(c){
  // completeness
  const required = ['id','nama','stok','minimum','sisa_hari','kebutuhan','tersedia','penerima','urgensi_level'];
  for (const k of required){
    if (isMissing(c[k])) return {status:'DATA_INCOMPLETE', catatan:'Field wajib kosong/NA'};
    if (['stok','minimum','sisa_hari','kebutuhan','tersedia','penerima','urgensi_level'].includes(k)){
      const n = Number(c[k]);
      if (!Number.isFinite(n)) {
        // could be NA string
        const s = String(c[k]).trim().toLowerCase();
        if (['na','n/a','null','-','none'].includes(s)) return {status:'DATA_INCOMPLETE', catatan:'Field wajib kosong/NA'};
        return {status:'INVALID', catatan:'Nilai numerik tidak valid'};
      }
    }
  }
  const stok=num(c.stok), minimum=num(c.minimum), sisa=num(c.sisa_hari), keb=num(c.kebutuhan), ter=num(c.tersedia);
  const penerima=intv(c.penerima), urg=intv(c.urgensi_level);
  if ([stok,minimum,sisa,keb,ter].some(x=>!Number.isFinite(x)) || !Number.isFinite(penerima) || !Number.isFinite(urg)){
    return {status:'INVALID', catatan:'Nilai numerik tidak valid'};
  }
  if (minimum <= 0) return {status:'INVALID', catatan:'minimum <= 0 (rasio tidak terdefinisi)'};
  if (stok < 0 || sisa < 0 || keb < 0 || ter < 0 || penerima < 0) return {status:'INVALID', catatan:'nilai numerik negatif tidak sah'};
  if (urg < 0 || urg > 4) return {status:'INVALID', catatan:'urgensi_level di luar rentang 0-4'};
  if (ter > stok + 1e-9) return {status:'INVALID', catatan:'tersedia melebihi stok'};
  return {status:'VALID', catatan:''};
}

function normalizeRecord(raw){
  const c = {
    id: String(raw.id ?? '').trim(),
    nama: String(raw.nama ?? '').trim(),
    stok: raw.stok,
    minimum: raw.minimum,
    sisa_hari: raw.sisa_hari,
    kebutuhan: raw.kebutuhan,
    tersedia: raw.tersedia,
    penerima: raw.penerima,
    urgensi_level: raw.urgensi_level,
    status: raw.status || 'DATA_INCOMPLETE',
    catatan: raw.catatan || '',
    data_origin: raw.data_origin || 'SYNTHETIC',
    seed: raw.seed ?? 42,
    // computed
    rasio:0, defisit:0,
    skorStok:0, skorRasio:0, skorSisaHari:0, skorDefisit:0, skorPenerima:0, skorUrgensi:0,
    m1:0,m2:0,s:0,kategori:'-',scored:false
  };
  const v = validateRecord(c);
  c.status = v.status; c.catatan = v.catatan;
  // if source marked stricter
  if (raw.status === 'DATA_INCOMPLETE') { c.status='DATA_INCOMPLETE'; if(!c.catatan) c.catatan='Ditandai DATA_INCOMPLETE oleh sumber'; }
  if (raw.status === 'INVALID') { c.status='INVALID'; if(!c.catatan) c.catatan='Ditandai INVALID oleh sumber'; }
  // parse numeric for display if possible
  const nStok=num(c.stok), nMin=num(c.minimum), nSisa=num(c.sisa_hari), nKeb=num(c.kebutuhan), nTer=num(c.tersedia);
  const nPen=intv(c.penerima), nUrg=intv(c.urgensi_level);
  c.stok = Number.isFinite(nStok)?nStok:0;
  c.minimum = Number.isFinite(nMin)?nMin:0;
  c.sisa_hari = Number.isFinite(nSisa)?nSisa:0;
  c.kebutuhan = Number.isFinite(nKeb)?nKeb:0;
  c.tersedia = Number.isFinite(nTer)?nTer:0;
  c.penerima = Number.isFinite(nPen)?nPen:0;
  c.urgensi_level = Number.isFinite(nUrg)?nUrg:0;
  computeDerived(c);
  return c;
}

function ensureUniqueIds(list){
  const seen = new Set();
  for (const c of list){
    if (!c.id) continue;
    if (seen.has(c.id)) { c.status='INVALID'; c.catatan = (c.catatan?c.catatan+'; ':'') + 'ID duplikat'; }
    seen.add(c.id);
  }
}

function minMaxInit(){ return {min:0,max:0,init:false}; }
function mmUpdate(mm,v){ if(!mm.init){mm.min=v;mm.max=v;mm.init=true;return;} if(v<mm.min)mm.min=v; if(v>mm.max)mm.max=v; }
function skorCost(x,mm){ if(!mm.init) return 0; if(mm.max===mm.min) return 50; return 100*(mm.max-x)/(mm.max-mm.min); }
function skorUrgency(x,mm){ if(!mm.init) return 0; if(mm.max===mm.min) return 50; return 100*(x-mm.min)/(mm.max-mm.min); }
function skorOrdinalUrgensi(level){ if(level<=0) return 0; if(level>=4) return 100; return level*25; }
function kategoriDariS(s){ if(s>=75) return 'PRIORITAS TINGGI'; if(s>=50) return 'PRIORITAS SEDANG'; return 'PRIORITAS RENDAH'; }

function hitungSemuaSkor(list){
  const ctx = {stok:minMaxInit(), rasio:minMaxInit(), sisa:minMaxInit(), defisit:minMaxInit(), penerima:minMaxInit(), hasValid:false};
  for(const c of list){
    computeDerived(c);
    if(c.status==='VALID'){
      mmUpdate(ctx.stok,c.stok); mmUpdate(ctx.rasio,c.rasio); mmUpdate(ctx.sisa,c.sisa_hari);
      mmUpdate(ctx.defisit,c.defisit); mmUpdate(ctx.penerima,c.penerima);
      ctx.hasValid=true;
    } else {
      c.scored=false; c.kategori='-';
    }
  }
  for(const c of list){
    if(c.status!=='VALID' || !ctx.hasValid){ c.scored=false; if(c.status!=='VALID') c.kategori='-'; continue; }
    c.skorStok = skorCost(c.stok, ctx.stok);
    c.skorRasio = skorCost(c.rasio, ctx.rasio);
    c.skorSisaHari = skorCost(c.sisa_hari, ctx.sisa);
    c.skorDefisit = skorUrgency(c.defisit, ctx.defisit);
    c.skorPenerima = skorUrgency(c.penerima, ctx.penerima);
    c.skorUrgensi = skorOrdinalUrgensi(c.urgensi_level);
    c.m1 = 0.50*c.skorStok + 0.30*c.skorRasio + 0.20*c.skorSisaHari;
    c.m2 = 0.50*c.skorDefisit + 0.30*c.skorPenerima + 0.20*c.skorUrgensi;
    c.s = 0.50*c.m1 + 0.50*c.m2;
    c.kategori = kategoriDariS(c.s);
    c.scored = true;
  }
}

function lebihPrioritas(a,b){
  if (a.s !== b.s) return a.s > b.s;
  if (a.m2 !== b.m2) return a.m2 > b.m2;
  if (a.m1 !== b.m1) return a.m1 > b.m1;
  return a.id < b.id;
}
function selectionSortRanking(arr){
  // manual selection sort (no Array.prototype.sort)
  for(let i=0;i<arr.length-1;i++){
    let best=i;
    for(let j=i+1;j<arr.length;j++){
      if(lebihPrioritas(arr[j], arr[best])) best=j;
    }
    if(best!==i){ const tmp=arr[i]; arr[i]=arr[best]; arr[best]=tmp; }
  }
  return arr;
}
function linearSearchById(list,id){
  for(let i=0;i<list.length;i++) if(list[i].id===id) return {index:i, record:list[i]};
  return null;
}

function fmt(n){ return Number.isFinite(n) ? n.toFixed(2) : '-'; }
function fmt1(n){ return Number.isFinite(n) ? Number(n).toFixed(1) : '-'; }

function renderSummary(){
  let valid=0, incomplete=0, invalid=0, ranked=0;
  for(const c of records){
    if(c.status==='VALID') valid++; else if(c.status==='DATA_INCOMPLETE') incomplete++; else if(c.status==='INVALID') invalid++;
    if(c.scored && c.status==='VALID') ranked++;
  }
  $('summary').innerHTML = `
    <div class="card"><b>Total</b><br>${records.length}</div>
    <div class="card"><b>VALID</b><br>${valid}</div>
    <div class="card"><b>DATA_INCOMPLETE</b><br>${incomplete}</div>
    <div class="card"><b>INVALID</b><br>${invalid}</div>
    <div class="card"><b>Ranked</b><br>${ranked}</div>
  `;
}

function renderAll(){
  const thead = $('tblAll').querySelector('thead');
  const tbody = $('tblAll').querySelector('tbody');
  thead.innerHTML = `<tr><th>ID</th><th>Nama</th><th>Stok</th><th>Min</th><th>Rasio</th><th>Sisa(hari)</th><th>Kebutuhan</th><th>Tersedia</th><th>Defisit</th><th>Penerima</th><th>Urg</th><th>Status</th><th>M1</th><th>M2</th><th>S</th><th>Kategori</th></tr>`;
  tbody.innerHTML = '';
  for(const c of records){
    const tr = document.createElement('tr');
    if(c.status==='INVALID') tr.className='invalid';
    if(c.status==='DATA_INCOMPLETE') tr.className='incomplete';
    tr.innerHTML = `<td>${esc(c.id)}</td><td>${esc(c.nama)}</td><td>${fmt1(c.stok)}</td><td>${fmt1(c.minimum)}</td><td>${fmt(c.rasio)}</td><td>${fmt1(c.sisa_hari)}</td><td>${fmt1(c.kebutuhan)}</td><td>${fmt1(c.tersedia)}</td><td>${fmt1(c.defisit)}</td><td>${c.penerima}</td><td>${c.urgensi_level}</td><td>${esc(c.status)}</td><td>${c.scored?fmt(c.m1):'-'}</td><td>${c.scored?fmt(c.m2):'-'}</td><td>${c.scored?fmt(c.s):'-'}</td><td>${esc(c.scored?c.kategori:'-')}</td>`;
    tr.onclick = ()=>fillForm(c);
    tbody.appendChild(tr);
  }
}

function renderRanking(){
  const thead = $('tblRanking').querySelector('thead');
  const tbody = $('tblRanking').querySelector('tbody');
  thead.innerHTML = `<tr><th>Rank</th><th>ID</th><th>Nama</th><th>M1</th><th>M2</th><th>S</th><th>Kategori</th><th>Alasan exclude</th></tr>`;
  tbody.innerHTML = '';
  const valid = records.filter(c=>c.status==='VALID' && c.scored);
  const arr = valid.map(c=>c);
  selectionSortRanking(arr);
  arr.forEach((c,i)=>{
    const tr=document.createElement('tr');
    tr.innerHTML = `<td>${i+1}</td><td>${esc(c.id)}</td><td>${esc(c.nama)}</td><td>${fmt(c.m1)}</td><td>${fmt(c.m2)}</td><td>${fmt(c.s)}</td><td>${esc(c.kategori)}</td><td></td>`;
    tbody.appendChild(tr);
  });
  // show excluded
  for(const c of records){
    if(c.status!=='VALID' || !c.scored){
      const tr=document.createElement('tr');
      tr.className = c.status==='INVALID'?'invalid':'incomplete';
      tr.innerHTML = `<td>-</td><td>${esc(c.id)}</td><td>${esc(c.nama)}</td><td>-</td><td>-</td><td>-</td><td>-</td><td>${esc(c.status)}: ${esc(c.catatan||'')}</td>`;
      tbody.appendChild(tr);
    }
  }
}

function esc(s){ return String(s??'').replace(/[&<>"]/g, m=>({ '&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;' }[m])); }

function fillForm(c){
  const f = $('formCrud');
  f.id.value = c.id; f.nama.value=c.nama; f.stok.value=c.stok; f.minimum.value=c.minimum; f.sisa_hari.value=c.sisa_hari;
  f.kebutuhan.value=c.kebutuhan; f.tersedia.value=c.tersedia; f.penerima.value=c.penerima; f.urgensi_level.value=c.urgensi_level;
}

function readForm(){
  const f = $('formCrud');
  return {
    id: f.id.value.trim(),
    nama: f.nama.value.trim(),
    stok: f.stok.value,
    minimum: f.minimum.value,
    sisa_hari: f.sisa_hari.value,
    kebutuhan: f.kebutuhan.value,
    tersedia: f.tersedia.value,
    penerima: f.penerima.value,
    urgensi_level: f.urgensi_level.value,
    data_origin:'SYNTHETIC', seed:42
  };
}

function upsertRecord(){
  const raw = readForm();
  if(!raw.id || !raw.nama){ statusMsg('ID dan Nama wajib.'); return; }
  const rec = normalizeRecord(raw);
  const found = linearSearchById(records, rec.id);
  if(found){
    const before = clone(found.record);
    records[found.index] = rec;
    undoStack.push({type:'UPDATE', before, after: clone(rec)});
    statusMsg(`Update ${rec.id} (status ${rec.status}).`);
  } else {
    records.push(rec);
    undoStack.push({type:'ADD', before:null, after: clone(rec)});
    statusMsg(`Tambah ${rec.id} (status ${rec.status}).`);
  }
  ensureUniqueIds(records);
  renderAll(); renderSummary();
}

function deleteById(){
  const id = $('formCrud').id.value.trim();
  if(!id){ statusMsg('Isi ID untuk hapus.'); return; }
  const found = linearSearchById(records, id);
  if(!found){ statusMsg(`ID ${id} tidak ditemukan.`); return; }
  const before = clone(found.record);
  records.splice(found.index,1);
  undoStack.push({type:'DELETE', before, after:null});
  statusMsg(`Hapus ${id}.`);
  renderAll(); renderSummary();
}

function undo(){
  const action = undoStack.pop(); // LIFO
  if(!action){ statusMsg('Tidak ada aksi untuk di-undo.'); return; }
  if(action.type==='ADD'){
    const found = linearSearchById(records, action.after.id);
    if(found) records.splice(found.index,1);
    statusMsg(`Undo ADD ${action.after.id}.`);
  } else if(action.type==='DELETE'){
    records.push(action.before);
    statusMsg(`Undo DELETE ${action.before.id}.`);
  } else if(action.type==='UPDATE'){
    const found = linearSearchById(records, action.after.id);
    if(found) records[found.index]=action.before;
    else {
      const found2 = linearSearchById(records, action.before.id);
      if(found2) records[found2.index]=action.before;
    }
    statusMsg(`Undo UPDATE ${action.before.id}.`);
  }
  renderAll(); renderRanking(); renderSummary();
}

async function loadData(){
  try{
    const res = await fetch('data.json');
    if(!res.ok) throw new Error('HTTP '+res.status);
    const json = await res.json();
    originalData = json.records || [];
    records = originalData.map(normalizeRecord);
    ensureUniqueIds(records);
    undoStack = [];
    renderAll(); renderRanking(); renderSummary();
    statusMsg(`Data dimuat: ${records.length} record (SYNTHETIC, seed 42).`);
  }catch(e){
    statusMsg('Gagal memuat data.json. Jalankan lewat server lokal (mis. python3 -m http.server) atau buka via GitHub Pages. Error: '+e.message);
  }
}

function doCalc(){
  ensureUniqueIds(records);
  hitungSemuaSkor(records);
  renderAll(); renderRanking(); renderSummary();
  const ranked = records.filter(c=>c.status==='VALID'&&c.scored).length;
  statusMsg(`Perhitungan selesai. VALID diranking: ${ranked}.`);
}

function doSearch(){
  const id = $('searchId').value.trim();
  if(!id){ statusMsg('Masukkan ID.'); return; }
  const found = linearSearchById(records, id); // manual linear search
  if(!found){ statusMsg(`ID ${id} tidak ditemukan (Linear Search).`); return; }
  fillForm(found.record);
  statusMsg(`Ditemukan: ${found.record.id} - ${found.record.nama} (status ${found.record.status}${found.record.scored?`, S=${fmt(found.record.s)}`:''}).`);
}

function resetData(){
  records = originalData.map(normalizeRecord);
  ensureUniqueIds(records);
  undoStack=[];
  renderAll(); renderRanking(); renderSummary();
  statusMsg('Data direset ke data awal.');
}

window.addEventListener('DOMContentLoaded', ()=>{
  $('btnLoad').onclick = loadData;
  $('btnCalc').onclick = doCalc;
  $('btnReset').onclick = resetData;
  $('btnSearch').onclick = doSearch;
  $('btnDelete').onclick = deleteById;
  $('btnUndo').onclick = undo;
  $('formCrud').addEventListener('submit', (e)=>{ e.preventDefault(); upsertRecord(); });
});
