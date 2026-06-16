#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <time.h>
// 2410511116 Ahmad Billal
// 2410511105 Omerio Orlando Manalu
// 2410511109 Muhammad Hanif
#ifdef _WIN32
    #include <windows.h> // Untuk windows
#else
    #include <unistd.h>  // Untuk linux / MacOs
#endif

// Warna ANSI
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define CYAN    "\033[36m"
#define MAGENTA "\033[35m"
#define YELLOW  "\033[33m"
#define WHITE   "\033[37m"
#define GRAY    "\033[90m"
#define LIGHTRED "\033[91m"
#define LIGHTGREEN "\033[92m"
#define ORANGE "\033[38;5;208m"
#define LIGHTBLUE "\033[94m"
#define LIGHTMAGENTA "\033[95m"
#define LIGHTCYAN "\033[96m"
#define LIGHTGRAY "\033[97m"

using namespace std;

struct gerak { // Kumpulan Variabel untuk Tgerak
    int Px, Py;
};

struct hadiah { // Kumpulan Variabel untuk Thadiah
    int x, y;
    string nama;
    int skor;
};

// Fungsi tunggu (detik) menggunakan time.h
void wait(float x) { 
    time_t start, current;
    time(&start);
    do {
        time(&current);
    } while (difftime(current, start) < x);
}

// Membuat Backup dari thadiah.txt
void createBackup() {
    hadiah h;
    fstream Filein("thadiah.txt", ios::in);
    fstream Fileout("thadiah_backup.txt", ios::out);

    if (!Filein || !Fileout) {
        cout << RED << "Tidak dapat membuka file thadiah.txt/thadiah_backup.txt" << RESET << endl;
        return;
    }
    while (Filein >> h.x >> h.y >> h.nama >> h.skor) {
        if (h.nama == "99") {
            break;
        }
        Fileout << h.x << " " << h.y << " " << h.nama << " " << h.skor << endl;
    }

    // Tambahkan batas terakhir
    Fileout << "99 99 99 99" << endl;

    Filein.close();
    Fileout.close();
}

// Fungsi menggambar papan
void GambarPapan(int lebar, int panjang, const vector<hadiah>& dafHadiah, const gerak& posisiPemain) {
    for (int t = -1; t <= panjang; t++) {
        for (int l = -1; l <= lebar; l++) {
            if ((t == -1 && l == -1) || (t == -1 && l == lebar) ||
                (t == panjang && l == -1) || (t == panjang && l == lebar)) { // Jika t dan l merupakan titik ujung dari setiap papan, maka print "*"
                cout << LIGHTGREEN << "*" << RESET;
            } else if (t == -1 || t == panjang) { // Untuk bagian atas dan bawah papan
                cout << LIGHTGREEN << "-" << RESET;
            } else if (l == -1 || l == lebar) { // Untuk bagian kiri dan kanan papan
                cout << LIGHTGREEN << "|" << RESET;
            } else if (posisiPemain.Px == l && posisiPemain.Py == t) { // Untuk titik awal dan akhir pemain
                cout << LIGHTRED << "O" << RESET;
            } else {
                bool ditemukan = false;
                for (const auto& h : dafHadiah) {
                    if (h.x == l && h.y == t) {
                        string teks = h.nama + to_string(h.skor);
                        vector<string> ListWarna = {LIGHTCYAN, LIGHTGRAY, RED, LIGHTBLUE, ORANGE, CYAN, MAGENTA, YELLOW};
                        int length = teks.length();
                        string warna = ListWarna[rand() % ListWarna.size()];  // Warna acak setiap kali gambar ulang
                        if (l + length <= lebar - 1) {
                            cout << warna << left << setw(length) << teks << RESET;
                            l += length - 1;
                        } else {
                            cout << " ";
                        }
                        ditemukan = true;
                        break;
                    }
                }
                if (!ditemukan) 
                    cout << " ";
            }
        }
        cout << endl;
    }
}

// Tambahkan fungsi untuk membaca skor awal dari file
int bacaSkorDariFile(const string& namaFile) {
    ifstream file(namaFile);
    string line;
    int skor = 0;
    while (getline(file, line)) {
        if (line.rfind("skor:", 0) == 0) { // jika diawali dengan "skor:"
            istringstream iss(line.substr(5));
            iss >> skor;
            break;
        }
    }
    return skor;
}

// Fungsi untuk menulis skor ke file thadiah.txt (overwrite baris skor saja)
void tulisSkorKeFile(const string& namaFile, int skorBaru) {
    ifstream fileIn(namaFile);
    vector<string> lines;
    string line;

    while (getline(fileIn, line)) {
        if (line.rfind("skor:", 0) == 0) {
            lines.push_back("skor: " + to_string(skorBaru));
        } else {
            lines.push_back(line);
        }
    }
    fileIn.close();

    ofstream fileOut(namaFile);
    for (const auto& l : lines) {
        fileOut << l << endl;
    }
    fileOut.close();
}

// Mengurutkan Gerak Berdasarkan X dan Y nya
void quicksortGerak(vector<gerak>& v, int left, int right) {
    int i = left, j = right, temp;
    gerak pivot = v[(left + right) / 2];  // Elemen tengah sebagai pivot
    
    while (i <= j) {
        while ((v[i].Px < pivot.Px) ||  (v[i].Px == pivot.Px && v[i].Py < pivot.Py)){
            i++;     // Geser kanan jika x masih lebih kecil dari pivot atau x sama dengan pivot tetapi y masih lebih kecil dari pivot
        }    
        while (v[j].Px > pivot.Px || (v[j].Px == pivot.Px && v[j].Py > pivot.Py)) {
            j--;     // Geser kiri jika x masih lebih besar dari pivot atau x sama dengan pivot tetapi y masih lebih besar dari pivot
        }
        
        if (i <= j) {
            gerak temp = v[i];
            v[i] = v[j];
            v[j] = temp;
            i = i+1;
            j = j-1;
        }
    }
    
    if (left < j){
        quicksortGerak(v, left, j);  /// Rekursif bagian kiri
    } 
    if (i < right) {
        quicksortGerak(v, i, right); // Rekursif bagian kanan
    }
}
// Mengurutkan Hadiah berdasarkan X dan Y
void quicksortHadiah(vector<hadiah>& v, int left, int right) {
    int i = left, j = right, temp;
    hadiah pivot = v[(left + right) / 2];  // Elemen tengah sebagai pivot

    while (i <= j) {
        while ((v[i].x < pivot.x) ||  (v[i].x == pivot.x && v[i].y < pivot.y)){
            i++;     // Geser kanan jika x masih lebih kecil dari pivot atau x sama dengan pivot tetapi y masih lebih kecil dari pivot
        }    
        while (v[j].x > pivot.x || (v[j].x == pivot.x && v[j].y > pivot.y)) {
            j--;     // Geser kiri jika x masih lebih besar dari pivot atau x sama dengan pivot tetapi y masih lebih besar dari pivot
        }

        if (i <= j) {
            hadiah temp = v[i];
            v[i] = v[j];
            v[j] = temp;
            i = i+1;
            j = j-1;
        }
    }

    if (left < j){
        quicksortHadiah(v, left, j);  /// Rekursif bagian kiri
    } 
    if (i < right) {
        quicksortHadiah(v, i, right); // Rekursif bagian kanan
    }
}

// Tambah hadiah
void tambahHadiah(int panjang, int lebar) {
    vector<hadiah> dafHadiah;
    hadiah h;
    fstream fileIn("thadiah.txt", ios::in);
    if(!fileIn){
        cout << "Tidak dapat membuka file thadiah.txt" << endl;
        return;
    }

    string baris;
    while (getline(fileIn, baris)) { // Untuk memasukkan semua data pada thadiah berdasarkan variabel ke dalam vector hadiah
        if (baris.rfind("skor:", 0) != 0) { // Skip baris skor
            istringstream iss(baris);
            iss >> h.x >> h.y >> h.nama >> h.skor;
            dafHadiah.push_back(h);
        }
    }
    fileIn.close(); 
    // Menampilkan daftar hadiah yang tersedia di thadiah.txt
    int index = 1;
    cout << "----------------------------------\n";
    cout << "|"
         << setw(3) << "x" << "   |"
         << setw(3) << "y" << "   |"
         << setw(6) << "nama" << "   |"
         << setw(5) << "skor" << "   |\n";
    cout << "----------------------------------\n";
    for (const auto& h : dafHadiah) {
        if(h.nama != "99"){ // Jika sampai di pembatas bawah, maka tidak di print dan selesai
            cout << "|"
                 << left << left << setw(3) << h.x << "   |"
                 << left << setw(3) << h.y << "   |"
                 << left << setw(6) << h.nama << "   |"
                 << left << setw(5) << h.skor << "   |\n";
        }
    }
    cout << "----------------------------------\n";
    char pilih;
    cout << "Ingin Mengisi(y/n): ";
    cin >> pilih;
    if(pilih == 'y' || pilih == 'Y'){  
        // Input gerakan baru
        cout << "Masukkan Posisi X: ";
        cin >> h.x;
        cout << "Masukkan Posisi Y: ";
        cin >> h.y; 
        cout << "Masukkan nama Hadiah (2 Karakter): ";
        cin >> h.nama; 
        cout << "Masukkan Skor: ";
        cin >> h.skor; 

        if(h.x >= lebar || h.y >= panjang){
            cout << "Hadiah " << h.nama << " melebihi papan!" << endl;
            return;
        }
        // Sisipkan sebelum 99 99 99 99 jika ada
        auto it = find_if(dafHadiah.begin(), dafHadiah.end(), [](const hadiah& he) {
            return he.x == 99 && he.y == 99 && he.nama == "99" && he.skor == 99;
        });
        
        if (it != dafHadiah.end()) {
            dafHadiah.insert(it, h); // Sisipkan sebelum 99 99 99 99
        } else {
            dafHadiah.push_back(h);  // Tambahkan di akhir jika tidak ada
        }

        quicksortHadiah(dafHadiah, 0, dafHadiah.size() - 1);

        // Cari ulang posisi 99 99 setelah sorting
        auto it99 = find_if(dafHadiah.begin(), dafHadiah.end(), [](const hadiah& he) {
            return he.x == 99 && he.y == 99 && he.nama == "99" && he.skor == 99;
        });

        // Menghapus Pembatas untuk tidak masuk ke hasil sorting
        if (it99 != dafHadiah.end()) {
            dafHadiah.erase(it99, dafHadiah.end());
        }
        // Tulis ulang ke file
        fstream fileOut("thadiah.txt", ios::out);
        if(!fileOut){
            cout << "File thadiah.txt tidak dapat dibuka.\n";
            return;
        }
        for (const auto& Hb : dafHadiah) { // Input dengan loop Hb = Hadiah Baru yang tersedia di vector dafHadiah
            fileOut << Hb.x << " " << Hb.y << " " << Hb.nama << " " << Hb.skor << endl;;
        }
        fileOut << 99 << " " << 99 << " " << "99" << " " << 99 << endl; // Reset skor di file
        fileOut << "skor: 0" << endl; // Reset skor di file
        cout << "Hadiah ditambahkan ke file.\n";
        fileOut.close();
    }
}

// Tambah gerakan
void tambahGerak(int panjang, int lebar) {
    vector<gerak> dafGerak;
    gerak g;
    
    // Baca seluruh isi file ke dalam vector
    fstream fileIn("tgerak.txt", ios::in);
    if(!fileIn){
        cout << RED << "Tidak dapat membuka file tgerak.txt" << RESET << endl;
        return;
    }
    string baris;
    while (getline(fileIn, baris)) { // Untuk memasukkan semua data pada tgerak berdasarkan variabel ke dalam vector gerak
        istringstream iss(baris);
        gerak g;
        iss >> g.Px >> g.Py;
        dafGerak.push_back(g);
    }
    fileIn.close();
    // Menampilkan daftar gerak yang tersedia di tgerak.txt
    int index = 1;
    cout << "---------------\n";
    cout << "|"
        << setw(3) << "x" << "   |"
        << setw(3) << "y" << "   |\n";
    cout << "---------------\n";
    for (const auto& g : dafGerak) {
        if(g.Py != 99) { // Jika sampai di pembatas bawah, maka tidak di print dan selesai
            cout << "|"
            << left << setw(3) << g.Px << "   |"
            << left << setw(3) << g.Py << "   |\n";
        }
    }
    cout << "---------------\n";
    char pilih;
    cout << "Ingin Mengisi(y/n): ";
    cin >> pilih;
    if(pilih == 'y' || pilih == 'Y'){  
        // Input gerakan baru
        cout << "Masukkan posisi Px Py: ";
        cin >> g.Px >> g.Py; 
        
        if(g.Px >= lebar || g.Py >= panjang){ // Memastikan Px dan Py tidak keluar papan
            cout << "Posisi Melebihi Papan!" << endl;
            return;
        }
        
        // Sisipkan sebelum 99 99 jika ada
        auto it = find_if(dafGerak.begin(), dafGerak.end(), [](const gerak& ge) {
            return ge.Px == 99 && ge.Py == 99;
        });
        
        if (it != dafGerak.end()) {
            dafGerak.insert(it, g); // Sisipkan sebelum 99 99
        } else {
            dafGerak.push_back(g);  // Tambahkan di akhir jika tidak ada
        }

        quicksortGerak(dafGerak, 0, dafGerak.size() - 1);

        // Cari ulang posisi 99 99 setelah sorting
        auto it99 = find_if(dafGerak.begin(), dafGerak.end(), [](const gerak& ge) {
            return ge.Px == 99 && ge.Py == 99;
        });
        if (it99 != dafGerak.end()) {
            dafGerak.erase(it99, dafGerak.end());
        }
        // Tulis ulang ke file
        fstream fileOut("tgerak.txt", ios::out);
        if(!fileOut){
           cout << RED << "Tidak dapat membuka file tgerak.txt" << RESET << endl;
            return;
        }
        for (const auto& gb : dafGerak) { // Input dengan Looping dengan Gb = Gerak baru yang tersedia di dafGerak
            fileOut << gb.Px << " " << gb.Py << endl;
        }
        fileOut << 99 << " " << 99 << endl;
        cout << "Gerakan ditambahkan ke file.\n";
        fileOut.close();
    }
}

// Simulasi
void simulasiLiteO(int lebar, int panjang) {
    vector<gerak> dafGerak;
    vector<hadiah> dafHadiah;

    // Baca ulang file gerak
    fstream motion("tgerak.txt", ios::in);
    if(!motion){
        cout << RED << "Tidak dapat membuka file tgerak.txt" << RESET << endl;
        return;
    }
    gerak g;
    while (motion >> g.Px >> g.Py)
        dafGerak.push_back(g);
    motion.close();

    // Baca ulang file hadiah
    fstream reward("thadiah.txt", ios::in);
    if(!reward){
        cout << RED << "Tidak dapat membuka file thadiah.txt" << RESET << endl;
        return;
    }
    string line;
    while (getline(reward, line)) {
        if (line.rfind("skor:", 0) != 0) {
            istringstream iss(line);
            hadiah h;
            iss >> h.x >> h.y >> h.nama >> h.skor;
            dafHadiah.push_back(h);
        }
    }
    reward.close();

    int skorPemain = bacaSkorDariFile("thadiah.txt");
    for (const auto& pos : dafGerak) {
        if(pos.Px == 99 && pos.Py == 99)
            break;
        for (size_t i = 0; i < dafHadiah.size(); ++i) {
            if (dafHadiah[i].x == pos.Px && dafHadiah[i].y == pos.Py) {
                skorPemain += dafHadiah[i].skor;
                dafHadiah.erase(dafHadiah.begin() + i); // Hapus hadiah yang dimakan
                break;
            }
        }

        // Clear screen
        #ifdef _WIN32
                system("cls"); // Windows
        #else
                system("clear"); // Linux/macOS
        #endif

        GambarPapan(lebar, panjang, dafHadiah, pos);
        cout << "Skor Pemain: " << skorPemain << endl;
        wait(1);
    }

    // Tulis skor ke file
    tulisSkorKeFile("thadiah.txt", skorPemain);
    cout << "Simulasi selesai. Skor akhir: " << skorPemain << endl;
    
    // Hapus hadiah yang sudah dikumpulkan dari file
    ofstream fileOut("thadiah.txt");
    for (const auto& h : dafHadiah) {
        fileOut << h.x << " " << h.y << " " << h.nama << " " << h.skor << endl;
    }
    fileOut << "skor: " << skorPemain << endl; // Simpan skor akhir
    fileOut.close();
}

// Fungsi Restart Game
void restartGame(int lebar, int panjang, gerak& pemain, vector<hadiah>& dafHadiah, int& skorPemain) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
        #endif
        hadiah h;
        fstream Filein("thadiah_backup.txt", ios::in);
        fstream Fileout("thadiah.txt", ios::out);
        
        if (!Filein || !Fileout) {
            cout << RED << "Gagal membuka file thadiah_backup.txt/thadiah.txt!" << RESET << endl;
            return;
        }
        
        while (Filein >> h.x >> h.y >> h.nama >> h.skor) {
            if (h.nama == "99") {
                break;
            }
            Fileout << h.x << " " << h.y << " " << h.nama << " " << h.skor << endl;
        }
        
        // Tambahkan batas terakhir
        Fileout << "99 99 99 99" << endl;
        
        Filein.close();
        Fileout.close();
        // Reset Posisi Pemain
        pemain = {0, 0};
        // Reset skor di program
        skorPemain = 0;
        
        // Write reset score to thadiah.txt (overwrites skor: line)
        tulisSkorKeFile("thadiah.txt", skorPemain);
        // Reload hadiah from restored file
        dafHadiah.clear();
        ifstream reward("thadiah_backup.txt");
        if(!reward){
            cout << RED << "Tidak dapat membuka file thadiah_backup.txt" << RESET << endl;
            return;
        }
        string line;
        while (getline(reward, line)) {
            if (line.rfind("skor:", 0) != 0) {
                istringstream iss(line);
                hadiah h;
                if (iss >> h.x >> h.y >> h.nama >> h.skor) {
                    dafHadiah.push_back(h);
                }
            }
        }
        reward.close();
        cout << "Permainan telah direset. Tekan enter untuk kembali ke menu utama.";
        cin.ignore();
        cin.get();
}

int main() {
    createBackup(); // Membuat isi backup pada hadiah_backup.txt
    
    // Aktifkan ANSI color di Windows
    #ifdef _WIN32
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hConsole != INVALID_HANDLE_VALUE) {
            DWORD mode = 0;
            if (GetConsoleMode(hConsole, &mode)) {
                mode |= 0x0004; 
                SetConsoleMode(hConsole, mode);
            }
        }
    #endif
    
    // Pendeklarasian vector untuk setiap kebutuhan game
    vector<gerak> daftarGerak;
    vector<hadiah> dafHadiah;
    gerak g;
    hadiah h;
    
    fstream fileGerak("tgerak.txt", ios::in);
    if(!fileGerak){
        cout << RED << "Tidak dapat membuka file tgerak.txt" << RESET << endl;
    }
    while (fileGerak >> g.Px >> g.Py)
    daftarGerak.push_back(g);
    fileGerak.close();
    
    // Inisialisasi skorPemain dengan membaca dari file
    int skorPemain = bacaSkorDariFile("thadiah.txt");
    
    // Baca hadiah dari file, kecuali baris skor
    fstream fileHadiah("thadiah.txt", ios::in);
    if(!fileHadiah){
        cout << RED << "Tidak dapat membuka file thadiah.txt" << RESET << endl;
    }
    string line;
    while (getline(fileHadiah, line)) {
        if (line.rfind("skor:", 0) != 0) {
            istringstream iss(line);
            if (iss >> h.x >> h.y >> h.nama >> h.skor) {
                dafHadiah.push_back(h);
            }
        }
    }
    fileHadiah.close();
    cout << "\n==== UAS ALGORTIMA PEMROGRAMAN ====\n";
    cout << "1. 2410511116 Ahmad Billal\n";
    cout << "2. 2410511105 Omerio Orlando Manalu\n";
    cout << "3. 2410511109 Muhammad Hanif\n";
    cout << "\n===================================\n";
    int lebar, panjang;
    cout << "Masukkan ukuran Papan:\n";
    cout << "Lebar\t: ";
    cin >> lebar;
    cout << "Panjang\t: ";
    cin >> panjang;
    int pilihan;
    gerak pemain = {0, 0}; // Inisialisasi posisi awal pemain
    
    do {
        cout << YELLOW << "\n##     ##   ####   ####         ####" << RESET << endl;
        cout << YELLOW << "##     ##    ##    ##         ##    ##" << RESET << endl;
        cout << YELLOW << "##     ##    ##    ####  #### ##    ##" << RESET << endl;
        cout << YELLOW << "####   ##    ##    ##         ##    ##" << RESET << endl;
        cout << YELLOW << "####   ##    ##    ####         ####  \n" << RESET << endl;
        cout << "\nMenu:\n";
        cout << "1. Tambah hadiah\n";
        cout << "2. Tambah gerak O\n";
        cout << "3. Simulasi Lite O\n";
        cout << "4. Restart Game\n";
        cout << "0. Keluar\n";
        cout << "Masukkan Menu: ";
        cin >> pilihan;
        cout << "\n";
        
        switch (pilihan) {
            case 1:
            tambahHadiah(panjang, lebar);
            createBackup(); // Membuat isi backup pada hadiah_backup.txt saat ada tambahan hadiah
            break;
            case 2:
            tambahGerak(panjang, lebar);
            break;
            case 3:
            simulasiLiteO(lebar, panjang);
            break;
            case 4:
            restartGame(lebar, panjang, pemain, dafHadiah, skorPemain);
            break;
            case 0:
            cout << "Keluar program, Terima Kasih Sudah Memainkan Game Ini.\n";
            break;
            default:
            cout << "Menu tidak valid.\n";
        }
    } while (pilihan != 0);
    
    return 0;
}
