#include "sosmed.h"

// =====================================
// BUAT LIST
// =====================================
void createListGroup(ListGroup &LG) {
    LG.first = NULL;
}

void createListNetizen(ListNetizen &LN) {
    LN.first = NULL;
    LN.last = NULL;
}

// =====================================
// SEARCH DATA
// =====================================
Group* findGroup(ListGroup LG, string id) {
    Group *p = LG.first;
    while (p != NULL) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

Netizen* findNetizen(ListNetizen LN, string id) {
    Netizen *p = LN.first;
    while (p != NULL) {
        if (p->id == id) {
            return p;
        }
        p = p->next;
    }
    return NULL;
}

Relasi* findRelasi(Group *G, string idNetizen) {
    if (G == NULL) return NULL;
    Relasi *r = G->firstRelasi;
    while (r != NULL) {
        if (r->netizen->id == idNetizen) {
            return r;
        }
        r = r->next;
    }
    return NULL;
}

// =====================================
// TAMBAH GROUP (INSERT LAST - PARENT SLL)
// =====================================
bool tambahGroup(ListGroup &LG, string id, string nama, string deskripsi) {
    if (findGroup(LG, id) != NULL) {
        return false;
    }

    Group *p = new Group;
    p->id = id;
    p->nama = nama;
    p->deskripsi = deskripsi;
    p->firstRelasi = NULL;
    p->next = NULL;

    if (LG.first == NULL) {
        LG.first = p;
    } else {
        Group *q = LG.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
    return true;
}

// =====================================
// TAMBAH NETIZEN (INSERT FIRST - CHILD DLL)
// =====================================
bool tambahNetizen(ListNetizen &LN, string id, string nama, string username) {
    if (findNetizen(LN, id) != NULL) {
        return false;
    }

    Netizen *p = new Netizen;
    p->id = id;
    p->nama = nama;
    p->username = username;
    p->prev = NULL;
    p->next = LN.first;

    if (LN.first != NULL) {
        LN.first->prev = p;
    } else {
        LN.last = p;
    }
    LN.first = p;

    return true;
}

// =====================================
// HUBUNGKAN GROUP & NETIZEN (MLL MODEL 1)
// INSERT AFTER / INSERT LAST SUB-LIST RELASI
// =====================================
bool hubungkanGroupNetizen(ListGroup &LG, ListNetizen &LN,
                           string idGroup, string idNetizen) {
    Group *G = findGroup(LG, idGroup);
    Netizen *N = findNetizen(LN, idNetizen);

    if (G == NULL || N == NULL) {
        return false;
    }

    // Cegah duplikasi keanggotaan pada group yang sama
    if (findRelasi(G, idNetizen) != NULL) {
        return false;
    }

    Relasi *R = new Relasi;
    R->netizen = N;
    R->next = NULL;

    // Insert Last pada sub-list relasi
    if (G->firstRelasi == NULL) {
        G->firstRelasi = R;
    } else {
        Relasi *q = G->firstRelasi;

        while (q->next != NULL) {
            q = q->next;
        }

        q->next = R;
    }

    return true;
}

// =====================================
// HAPUS GROUP (BESERTA SUB-LIST RELASINYA)
// =====================================
bool hapusGroup(ListGroup &LG, string id) {
    Group *p = LG.first;
    Group *prev = NULL;

    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }

    if (p == NULL) {
        return false;
    }

    // Hapus seluruh node Relasi di bawah Group ini terlebih dahulu
    Relasi *r = p->firstRelasi;
    while (r != NULL) {
        Relasi *temp = r;
        r = r->next;
        delete temp;
    }
    p->firstRelasi = NULL;

    // Hapus node Group dari SLL
    if (prev == NULL) {
        LG.first = p->next;
    } else {
        prev->next = p->next;
    }
    delete p;

    return true;
}

// =====================================
// HAPUS NETIZEN (CASCADE DELETE RELASI DI SEMUA GROUP)
// =====================================
bool hapusNetizen(ListGroup &LG, ListNetizen &LN, string id) {
    Netizen *N = findNetizen(LN, id);
    if (N == NULL) {
        return false;
    }

    // Telusuri semua Group untuk memutus node Relasi yang menunjuk ke Netizen ini
    Group *G = LG.first;
    while (G != NULL) {
        Relasi *r = G->firstRelasi;
        Relasi *prevR = NULL;

        while (r != NULL) {
            if (r->netizen == N) {
                Relasi *hapus = r;
                if (prevR == NULL) {
                    G->firstRelasi = r->next;
                } else {
                    prevR->next = r->next;
                }
                r = r->next;
                delete hapus;
            } else {
                prevR = r;
                r = r->next;
            }
        }
        G = G->next;
    }

    // Hapus node Netizen dari Double Linked List
    if (N->prev != NULL) {
        N->prev->next = N->next;
    } else {
        LN.first = N->next;
    }

    if (N->next != NULL) {
        N->next->prev = N->prev;
    } else {
        LN.last = N->prev;
    }
    delete N;

    return true;
}

// =====================================
// HITUNG MEMBER GROUP
// =====================================
int hitungMember(Group *G) {
    if (G == NULL) return 0;

    int count = 0;
    Relasi *r = G->firstRelasi;
    while (r != NULL) {
        count++;
        r = r->next;
    }
    return count;
}

// =====================================
// TAMPIL SEMUA GROUP DAN MEMBER
// =====================================
void tampilSemuaGroup(ListGroup LG) {
    if (LG.first == NULL) {
        cout << "\nBelum ada data Group!\n";
        return;
    }

    Group *G = LG.first;
    cout << "\n===== SELURUH DATA GROUP =====\n";

    while (G != NULL) {
        cout << "\nID Group   : " << G->id;
        cout << "\nNama Group : " << G->nama;
        cout << "\nDeskripsi  : " << G->deskripsi;
        cout << "\nDaftar Member:\n";

        if (G->firstRelasi == NULL) {
            cout << "- Belum ada member\n";
        } else {
            Relasi *r = G->firstRelasi;
            while (r != NULL) {
                cout << "- " << r->netizen->nama
                     << " (" << r->netizen->username << ")\n";
                r = r->next;
            }
        }
        cout << "-----------------------------\n";
        G = G->next;
    }
}

// =====================================
// TAMPIL GROUP BERDASARKAN NETIZEN
// =====================================
void tampilGroupDariNetizen(ListGroup LG, ListNetizen LN, string idNetizen) {
    Netizen *N = findNetizen(LN, idNetizen);
    if (N == NULL) {
        cout << "\nNetizen tidak ditemukan!\n";
        return;
    }

    cout << "\nGroup yang diikuti oleh " << N->nama << ":\n";
    bool ada = false;
    Group *G = LG.first;

    while (G != NULL) {
        if (findRelasi(G, idNetizen) != NULL) {
            cout << "- " << G->nama << " (" << G->id << ")\n";
            ada = true;
        }
        G = G->next;
    }

    if (!ada) {
        cout << "Netizen belum bergabung dengan Group mana pun.\n";
    }
}

// =====================================
// TAMPIL MEMBER BERDASARKAN GROUP
// =====================================
void tampilMemberDariGroup(ListGroup LG, string idGroup) {
    Group *G = findGroup(LG, idGroup);
    if (G == NULL) {
        cout << "\nGroup tidak ditemukan!\n";
        return;
    }

    cout << "\nMember Group " << G->nama << ":\n";
    if (G->firstRelasi == NULL) {
        cout << "Belum ada member.\n";
        return;
    }

    Relasi *r = G->firstRelasi;
    while (r != NULL) {
        cout << "- " << r->netizen->nama
             << " | " << r->netizen->username << "\n";
        r = r->next;
    }
}

// =====================================
// GROUP MEMBER TERBANYAK DAN TERSEDIKIT
// =====================================
void tampilGroupTerbanyakTersedikit(ListGroup LG) {
    if (LG.first == NULL) {
        cout << "\nBelum ada data Group!\n";
        return;
    }

    int maksimal = -1;
    int minimal = -1;
    Group *G = LG.first;

    while (G != NULL) {
        int jumlah = hitungMember(G);
        if (maksimal == -1 || jumlah > maksimal) maksimal = jumlah;
        if (minimal == -1 || jumlah < minimal) minimal = jumlah;
        G = G->next;
    }

    cout << "\n===== GROUP MEMBER TERBANYAK =====\n";
    G = LG.first;
    while (G != NULL) {
        if (hitungMember(G) == maksimal) {
            cout << G->nama << " - " << maksimal << " member\n";
        }
        G = G->next;
    }

    cout << "\n===== GROUP MEMBER TERSEDIKIT =====\n";
    G = LG.first;
    while (G != NULL) {
        if (hitungMember(G) == minimal) {
            cout << G->nama << " - " << minimal << " member\n";
        }
        G = G->next;
    }
}
