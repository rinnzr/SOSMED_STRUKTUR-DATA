#include "sosmed.h"
#include <limits>

int main() {

    ListGroup LG;
    ListNetizen LN;

    createListGroup(LG);
    createListNetizen(LN);

    int pilihan;

    string id, nama, deskripsi, username;
    string idGroup, idNetizen;

    do {

        cout << "\n====================================";
        cout << "\n       PROGRAM DATA SOSIAL MEDIA";
        cout << "\n====================================";
        cout << "\n1. Tambah Data Group";
        cout << "\n2. Tambah Data Netizen";
        cout << "\n3. Hubungkan Group dan Netizen";
        cout << "\n4. Hapus Data Group";
        cout << "\n5. Hapus Data Netizen";
        cout << "\n6. Tampilkan Semua Group dan Member";
        cout << "\n7. Tampilkan Group dari Netizen";
        cout << "\n8. Tampilkan Member dari Group";
        cout << "\n9. Group Member Terbanyak dan Tersedikit";
        cout << "\n0. Keluar";
        cout << "\n====================================";
        cout << "\nPilih Menu: ";

        cin >> pilihan;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (pilihan) {

        case 1:
            cout << "\n=== TAMBAH GROUP ===\n";
            cout << "ID Group       : ";
            getline(cin, id);
            cout << "Nama Group     : ";
            getline(cin, nama);
            cout << "Deskripsi      : ";
            getline(cin, deskripsi);

            if (tambahGroup(LG, id, nama, deskripsi)) {
                cout << "\nGroup berhasil ditambahkan!\n";
            } else {
                cout << "\nID Group sudah digunakan!\n";
            }
            break;

        case 2:
            cout << "\n=== TAMBAH NETIZEN ===\n";
            cout << "ID Netizen     : ";
            getline(cin, id);
            cout << "Nama Netizen   : ";
            getline(cin, nama);
            cout << "Username       : ";
            getline(cin, username);

            if (tambahNetizen(LN, id, nama, username)) {
                cout << "\nNetizen berhasil ditambahkan!\n";
            } else {
                cout << "\nID Netizen sudah digunakan!\n";
            }
            break;

        case 3:
            cout << "\n=== HUBUNGKAN GROUP DAN NETIZEN ===\n";
            cout << "ID Group       : ";
            getline(cin, idGroup);
            cout << "ID Netizen     : ";
            getline(cin, idNetizen);

            if (hubungkanGroupNetizen(LG, LN, idGroup, idNetizen)) {
                cout << "\nRelasi berhasil dibuat!\n";
            } else {
                cout << "\nRelasi gagal dibuat!\n";
                cout << "Periksa ID atau pastikan relasi belum ada.\n";
            }
            break;

        case 4:
            cout << "\n=== HAPUS GROUP ===\n";
            cout << "ID Group yang dihapus: ";
            getline(cin, id);

            if (hapusGroup(LG, id)) {
                cout << "\nGroup berhasil dihapus!\n";
            } else {
                cout << "\nGroup tidak ditemukan!\n";
            }
            break;

        case 5:
            cout << "\n=== HAPUS NETIZEN ===\n";
            cout << "ID Netizen yang dihapus: ";
            getline(cin, id);

            if (hapusNetizen(LG, LN, id)) {
                cout << "\nNetizen berhasil dihapus!\n";
            } else {
                cout << "\nNetizen tidak ditemukan!\n";
            }
            break;

        case 6:
            tampilSemuaGroup(LG);
            break;

        case 7:
            cout << "\n=== CARI GROUP BERDASARKAN NETIZEN ===\n";
            cout << "ID Netizen: ";
            getline(cin, idNetizen);
            tampilGroupDariNetizen(LG, LN, idNetizen);
            break;

        case 8:
            cout << "\n=== CARI MEMBER BERDASARKAN GROUP ===\n";
            cout << "ID Group: ";
            getline(cin, idGroup);
            tampilMemberDariGroup(LG, idGroup);
            break;

        case 9:
            tampilGroupTerbanyakTersedikit(LG);
            break;

        case 0:
            cout << "\nTerima kasih telah menggunakan program!\n";
            break;

        default:
            cout << "\nPilihan tidak tersedia!\n";
        }

    } while (pilihan != 0);

    return 0;
}
