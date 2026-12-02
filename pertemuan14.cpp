#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Define variables
char userMenuChoice;
bool is_borrow = false;
const int maximalBorrow = 2;
int borrowCount = 0;

struct Books {
	string id;
	string title;
	string editor;
	string publisher;
	bool is_available;
};
//digunakan bersamaan vector untuk menyimpan data dari books

struct Student {
	string id;
	string name;
	bool is_borrow;
	int borrowCount;
	vector<string> borrowedBookId;
};
//digunakan bersamaan vectir untuk menyimpan data dari siswa

vector<string> menuOption = {
	"Lihat tabel ('T')",
	"Lihat pinjaman saya ('S')",
	"Pinjam buku ('P')",
	"Kembalikan buku ('K')",
	"Keluar ('L')"
};
//digunakan untuk menyimpan opsi menu

vector<Books> BookList = {
	{"01", "Buku ABC", "editor", "publisher", true},
	{"02", "Buku DEF", "editor", "publisher", false},
	{"03", "Buku GHI", "editor", "publisher", true},
	{"04", "Buku JKL", "editor", "publisher", false}
};
//digunakan untuk menyimpan list buku

vector<Student> StudentList = {
	{"01", "Sari", true, 2, {"01", "02"}},
	{"02", "Ica", false, 0, {}},
	{"03", "Chelsea", false, 0, {}}
};
//menyimoan list siswa

Student& currentStudent = StudentList[0];
//deklarasi current siswa sebagai siswa dengan urutan index 0

void syncStudentState() {
	borrowCount = currentStudent.borrowedBookId.size();
	is_borrow = (borrowCount > 0);
	currentStudent.borrowCount = borrowCount;
	currentStudent.is_borrow = is_borrow;
}
//Function untuk mensinkronkan antara data borrowCount & is borrow vector Student dengan currentStudent 

void printMenu(vector<string>& options) {
	for (int i = 0; i < options.size(); i++) {
		cout << options[i] << endl;
	}
}

void showBookTable() {
	cout << "ID | JUDUL | PENGARANG | PENERBIT | TERSEDIA |" << endl;
	for (int i = 0; i < BookList.size(); i++) {
		cout << BookList[i].id << " | "
			<< BookList[i].title << " | "
			<< BookList[i].editor << " | "
			<< BookList[i].publisher << " | "
			<< (BookList[i].is_available ? 1 : 0) << " | " << endl;
	}
}
//Menampilkan tabel buku dan isi isinya

void myBorrowedBook() {
	syncStudentState();
	//memanggil fungsi untuk mensinkronkan data Student

	cout << "Nomor siswa " << currentStudent.id;
	if (!currentStudent.is_borrow) {
		cout << " tidak sedang meminjam buku" << endl;
	}
	else {
		cout << " sedang meminjam buku ";
		for (int i = 0; i < currentStudent.borrowedBookId.size(); i++) {
			cout << currentStudent.borrowedBookId[i];
			if (i + 1 < currentStudent.borrowedBookId.size()) {
				cout << ", ";
			}
		}
		cout << endl;
	}
	//Menampilkan apakah siswa meminjam buku atau tidak
	//ditentukan dari variable is_borrow, jika is_borrow false maka siswa tidak meminjam apa apa
	//jika is borrow true maka menampilkan buku apa aja yang dipinjam  oleh siswa melalui currentStudent.borrowedBookId

	cout << "\n";
}
//Fungsi untuk peminjaman buku

void borrowBook() {
	syncStudentState();

	if (currentStudent.is_borrow == true && currentStudent.borrowCount >= maximalBorrow) {
		cout << "Maaf peminjaman ditolak, anda sudah meminjam 2 buku!" << endl;
	}
	else {
		string bookTargetId;
		cout << "Buku mana yang ingin kamu pinjam? masukkan id buku" << endl;
		printMenu(menuOption);
		//menampilkan tabel buku sebelum melanutkan peminjaman
		cin >> bookTargetId;
		//Mendeklarasi buukTargetId untuk meletakkan book id yang menjadi target pengembalian

		int foundIdx = -1;
		for (int i = 0; i < BookList.size(); i++) {
			if (BookList[i].id == bookTargetId) {
				foundIdx = i;
				break;
			}
		}
		//mencari id buku yang menjadi target, jika ditemuka makan foundIdx diubah menjadi 1


		if (foundIdx == -1) {
			cout << "Mohon maaf buku " << bookTargetId << " tidak ada di dalam daftar" << endl;
		}
		else if (!BookList[foundIdx].is_available) {
			cout << "Mohon maaf buku sedang dipinjam." << endl;
		}
		else {
			BookList[foundIdx].is_available = false;
			currentStudent.borrowedBookId.push_back(bookTargetId);
			syncStudentState();
			cout << "Buku berhasil dipinjam, berhasil memperbarui status buku" << endl;
		}
		//Jika foundIdx -1 maka akan menampilkan nbuku tidk ada didalam daftar
		//Jika bukunya tidak available maka buku sedang dipinjam
		//Jika available maka buku dipinjam dan memperbarui status buku
	}
}
//Fungsi untuk peminjaman Buku

void returnBook() {
	syncStudentState();
	string bookTargetId;
	//Mensinkronkan data student
	//membuat variable bookTargetId

	if (currentStudent.is_borrow == false) {
		cout << "Maaf tidak ada buku untuk dikembalikan" << endl;
	}
	//jika isborrow false maka tidak bisa mengembalikan buku
	else {
		cout << "Masukkan id buku yang ingin dikembalikan" << endl;
		cin >> bookTargetId;
		//memasukkan id buku yg ingin dikembalikan

		int foundIdx = -1;
		for (int i = 0; i < currentStudent.borrowedBookId.size(); i++) {
			if (currentStudent.borrowedBookId[i] == bookTargetId) {
				foundIdx = i;
				break;
			}
		}
		//mencari id buku tersebut di currentStudent.borrowBookId

		if (foundIdx == -1) {
			cout << "Buku tidak ditemukan pada daftar pinjaman siswa" << endl;
		}
		//Jika tidak ditemukan/foundIdx -1 maka menampilkan buku tidak ada
		else {
			currentStudent.borrowedBookId.erase(currentStudent.borrowedBookId.begin() + foundIdx);
			syncStudentState();

			for (int i = 0; i < BookList.size(); i++) {
				if (BookList[i].id == bookTargetId) {
					BookList[i].is_available = true;
					break;
				}
			}
			cout << "Buku berhasil dikembalikan, berhasil memperbarui status buku" << endl;
		}
		//jika ketemu maka menghapus data dari borrowedbookid kemudian sinkronisasi data 
		//memperbarui data
	}
}



int main() {
	cout << "Selamat datang di perpustakaan sekolah!" << endl;
	cout << "\n";

	do {
		cout << "Pilihan menu :" << endl;
		printMenu(menuOption);
		cout << '\n';
		cout << "Your Input :";
		cin >> userMenuChoice;

		if (userMenuChoice == 'T') {
			showBookTable();
		}
		else if (userMenuChoice == 'S') {
			myBorrowedBook();
		}
		else if (userMenuChoice == 'P') {
			borrowBook();
		}
		else if (userMenuChoice == 'K') {
			returnBook();
		}
		else if (userMenuChoice == 'L') {
			cout << "Program ditutup, terima kasih" << endl;
		}
		else {
			cout << "Invalid Input" << endl;
		}
	} while (userMenuChoice != 'L');
	//perulangan menampilkan data
	//agar ketika sudah memilih menu maka tidak akan berakhir

	return 0;
}