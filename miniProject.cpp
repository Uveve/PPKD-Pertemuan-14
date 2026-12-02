#include <iostream>
#include <vector>

using namespace std;

struct Buku {
    string id;
    string judul;
    string pengarang;
    string penerbit;
    bool tersedia;
};

struct Siswa {
    string id;
    vector<string> meminjam;
};

void showTable(const vector<Buku>& daftar) {
    cout << "ID  |" << "   JUDUL  |" << "   PENGARANG  |" << "   PENERBIT  |" << "  TERSEDIA" << endl;
    cout << "-------------------------------------------------------" << endl;

    for (const auto& buku : daftar) {
        cout << buku.id << "  |  " << buku.judul << "  |  " << buku.pengarang << "  |  "  << buku.penerbit << "  |  " << buku.tersedia << endl; 
    }
}

void showBorrowed(const Siswa &siswa) {
    int borrowedCount = siswa.meminjam.size();
    if (borrowedCount > 0) {
        cout << "Nomor siswa " << siswa.id << " sedang meminjam buku ";
        for (int i = 0; i < borrowedCount; i++) {
            cout << siswa.meminjam[i];
            if (borrowedCount - 1 - i > 0) {
                cout << ", ";
            } 
        }
        cout << endl;
    }
}

void borrowBook(Siswa &siswa, vector<Buku>& daftar) {
    string input;
    int borrowedCount = siswa.meminjam.size();
    if (borrowedCount < 2) {
        cout << "Tulis ID buku yang akan dipinjam: " << endl;
        cout << "Your input: ";
        cin >> input;
        int index = 0;
        bool found = false;
        for (auto& buku : daftar) {
            if (buku.id == input) {
                found = true;
                if (daftar[index].tersedia == 0) {
                    siswa.meminjam.push_back(input);
                    cout << "Siswa " << siswa.id << " Telah berhasil meminjam buku " << input << endl;
                    daftar[index].tersedia = 1;
                } else {
                    found = true;
                    cout << "Mohon maaf buku sedang dipinjam" << endl;
                    break;
                }
            }
            index++;
        }
        if (!found) {
            cout << "Mhhon maaf buku " << input << " tidak ada di dalam daftar" << endl;
        }
    } else {
        cout << "Anda sudah meminjam 2 buku, tidak bisa meminjam lagi" << endl;
    }
}

void returnBook(Siswa &siswa, vector<Buku>& daftar) {
    string input;

    cout << "Tulis ID buku yang akan dikembalikan: " << endl;
    cout << "Your input: ";
    cin >> input;
    int index = 0;
    bool found = false;
    for (auto& buku : siswa.meminjam) {
        if (buku == input) {
            found = true;
            siswa.meminjam.erase(siswa.meminjam.begin() + index);
            cout << "Siswa " << siswa.id << " Telah berhasil mengembalikan buku " << input << endl;
        }
        index++;
    }
    if (found) {
        int index2 = 0;
        for (auto& buku : daftar) {
            if (buku.id == input) {
                daftar[index2].tersedia = 0;
            }
            index++;
        }
    } else {
        cout << "Anda tidak meminjam buku ini" << endl;
    }
}


int main() {
    vector<Buku> daftarBuku = {
        {"01", "judul1", "Pengarang1", "Penerbit1", 0},
        {"02", "judul2", "Pengarang2", "Penerbit2", 0},
        {"03", "judul3", "Pengarang3", "Penerbit3", 0},
        {"04", "judul4", "Pengarang4", "Penerbit4", 0}
    };
    vector<Siswa> daftarSiswa = {
        {"007", {}}
    };






    bool inMenu = false;
    char input;
    bool loop = true;
    cout << "Selamat datang di perpustakaan sekolah!" << endl;
    while(loop) {
        cout << "Pilihan menu:" << endl;
        cout << "   1. LIhat tabel ('T')" << endl;
        cout << "   2. LIhat pinjaman saya ('S')" << endl;
        cout << "   3. Pinjam buku ('P')" << endl;
        cout << "   4. Kembalikan buku ('K')" << endl;
        if (inMenu) {
            cout << "   5. Keluar ('L')" << endl;
        }
        cout << "Your input: ";
        cin >> input;
        switch(input) {
            case 'T':
                inMenu = true;
                showTable(daftarBuku);
                break;
            case 'S': 
                inMenu = true;
                showBorrowed(daftarSiswa[0]);
                break;
            case 'P':
                inMenu = true;
                borrowBook(daftarSiswa[0], daftarBuku);
                break;
            case 'K':
                inMenu = true; 
                returnBook(daftarSiswa[0], daftarBuku);
                break;
            case 'L':
                inMenu = false;
                loop = false;
                cout << "Program ditutup" << endl << endl;
                cout << "Terima kasih" << endl;
                break;
            default:
                cout << "Input tidak ada di pilihan menu" << endl << endl;
                break;

        }
    }

}