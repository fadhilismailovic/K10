#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include "model.hpp"
#include <string>

Node* createNode(const Candidate& c);
void insertBack(Node*& head, const Candidate& c);
void insertFront(Node*& head, const Candidate& c);
Node* findById(Node* head, const std::string& id);
bool updateById(Node* head, const std::string& id, const Candidate& updated, Candidate& oldOut);
bool deleteById(Node*& head, const std::string& id, Candidate& deletedOut);
int countNodes(Node* head);
void clearList(Node*& head);
void printAll(Node* head);
void printOne(const Candidate& c, int rank = -1);
Node* cloneList(Node* head);

#endif
