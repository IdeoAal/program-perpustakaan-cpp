#include <iostream>
#include <vector>
#include <string>
#include <cctype>


using namespace std;


struct buku {
   string noID;
   string judul;
   string pengarang;
   string penerbit;
   bool status;
};


void pilihMenu() {
   cout << "\nPilihan Menu: " << endl;
   cout << "\t1. Lihat Tabel ('T')" << endl;
   cout << "\t2. Lihat pinjaman saya ('S')" << endl;
   cout << "\t3. Pinjam buku ('P')" << endl;
   cout << "\t4. Kembalikan Buku ('K')" << endl;
   cout << "\t5. Keluar ('L')" << endl;
}


void pilihanT(const vector<buku>& daftarBuku) {
   cout << "\nID | Judul | Pengarang | Penerbit | Status" << endl;
   cout << "----------------------------------------------------" << endl;
   for (const buku& x : daftarBuku) {
       cout << x.noID << " | " << x.judul << " | " << x.pengarang << " | " << x.penerbit << " | "
            << (x.status ? "Tersedia" : "Dipinjam") << endl;
   }
}


void pilihanS(const vector<buku>& pinjamanSaya) {
   cout << "Anda sedang meminjam buku";
   if (pinjamanSaya.empty()) {
       cout << "Anda belum meminjam buku apapun." << endl;
       return;
   }
   for (const buku& x : pinjamanSaya) {
       cout << " "<< x.noID << " " ;
   }
}


void pilihanP(vector<buku>& daftarBuku, vector<buku>& pinjamanSaya) {
   if (pinjamanSaya.size() >= 2) {
       cout << "\nAnda sudah meminjam 2 buku, tidak bisa meminjam lagi" << endl;
       return;
   }


   string idCari;
   cout << "\nMasukkan ID Buku yang ingin dipinjam: ";
   cin >> idCari;


   for (buku& x : daftarBuku) {
       if (x.noID == idCari) {
           if (x.status == true) {
               x.status = false;
               pinjamanSaya.push_back(x);
               cout << "Anda berhasil meminjam buku: " << x.judul << endl;
           } else {
               cout << "Mohon maaf, buku sedang dipinjam " << endl;
           }
           return;
       }
   }
   cout << "ID Buku tidak tersedia dalam daftar" << endl;
}


void pilihanK(vector<buku>& daftarBuku, vector<buku>& pinjamanSaya) {
   if (pinjamanSaya.empty()) {
       cout << "\nAnda tidak memiliki buku yang perlu dikembalikan." << endl;
       return;
   }


   string idKembali;
   cout << "\nMasukkan ID Buku yang ingin dikembalikan: ";
   cin >> idKembali;


   for (size_t i = 0; i < pinjamanSaya.size(); i++) {
       if (pinjamanSaya[i].noID == idKembali) {
           for (buku& b : daftarBuku) {
               if (b.noID == idKembali) {
                   b.status = true;
                   break;
               }
           }
           cout << "Buku '" << pinjamanSaya[i].judul << "' telah dikembalikan." << endl;
           pinjamanSaya.erase(pinjamanSaya.begin() + i);
           return;
       }
   }
   cout << "Anda tidak sedang meminjam buku dengan ID tersebut." << endl;
}


int main() {
   vector<buku> daftarBuku = {
       {"01", "Judul1", "Pengarang1", "Penerbit1", 1},
       {"02", "Judul2", "Pengarang2", "Penerbit2", 0},
       {"03", "Judul3", "Pengarang3", "Penerbit3", 1},
       {"04", "Judul4", "Pengarang4", "Penerbit4", 0}
   };


   vector<buku> pinjamanSaya;
   for (const buku& b : daftarBuku) {
       if (b.status == 0) {
           pinjamanSaya.push_back(b);
       }
   }


   cout << "Selamat Datang di Perpustakaan Sekolah!" << endl;
   char pilihan;


   do {
       pilihMenu();
       cout << "Your Input: ";
       cin >> pilihan;
       pilihan = toupper(pilihan);


       switch (pilihan) {
           case 'T':
               pilihanT(daftarBuku);
               break;
           case 'S':
               pilihanS(pinjamanSaya);
               break;
           case 'P':
               pilihanP(daftarBuku, pinjamanSaya);
               break;
           case 'K':
               pilihanK(daftarBuku, pinjamanSaya);
               break;
           case 'L':
               cout << "Terima kasih telah berkunjung. Sampai jumpa!" << endl;
               break;
           default:
               cout << "Pilihan tidak tersedia" << endl;
               break;
       }
   } while (pilihan != 'L');


   return 0;
}



