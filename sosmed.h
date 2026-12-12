#ifndef SOSMED_H_INCLUDED
#define SOSMED_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

struct Group;
struct Netizen;
struct Relasi;

// ===============================
// STRUCT RELASI (SUB-LIST MODEL 1)
// SINGLE LINKED LIST
// ===============================
struct Relasi {
    Netizen *netizen;   // Pointer menunjuk langsung ke node Netizen di ListNetizen
    Relasi *next;       // Pointer ke anggota berikutnya dalam group yang sama
};

// ===============================
// STRUCT GROUP (LIST PARENT - L1)
// SINGLE LINKED LIST
// ===============================
struct Group {
    string id;
    string nama;
    string deskripsi;

    Relasi *firstRelasi; // Pointer ke awal sub-list relasi (Model 1)
    Group *next;
};

struct ListGroup {
    Group *first;
};

// ===============================
// STRUCT NETIZEN (LIST CHILD - L2)
// DOUBLE LINKED LIST
// ===============================
struct Netizen {
    string id;
    string nama;
    string username;

    Netizen *prev;
    Netizen *next;
};

struct ListNetizen {
    Netizen *first;
    Netizen *last;
};

// ===============================
// DEKLARASI FUNGSI ADT
// ===============================
void createListGroup(ListGroup &LG);
void createListNetizen(ListNetizen &LN);

Group* findGroup(ListGroup LG, string id);
Netizen* findNetizen(ListNetizen LN, string id);
Relasi* findRelasi(Group *G, string idNetizen);

bool tambahGroup(ListGroup &LG, string id, string nama, string deskripsi);
bool tambahNetizen(ListNetizen &LN, string id, string nama, string username);
bool hubungkanGroupNetizen(ListGroup &LG, ListNetizen &LN, string idGroup, string idNetizen);

bool hapusGroup(ListGroup &LG, string id);
bool hapusNetizen(ListGroup &LG, ListNetizen &LN, string id);

void tampilSemuaGroup(ListGroup LG);
void tampilGroupDariNetizen(ListGroup LG, ListNetizen LN, string idNetizen);
void tampilMemberDariGroup(ListGroup LG, string idGroup);

int hitungMember(Group *G);
void tampilGroupTerbanyakTersedikit(ListGroup LG);

#endif // SOSMED_H_INCLUDED
