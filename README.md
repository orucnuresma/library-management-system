📚 Library Management System (C)

A simple Library Management System implemented in C.
The program manages book categories and books using dynamic memory allocation and stores data in text files for persistence.

This project demonstrates:
Struct-based data modeling
Dynamic memory management (malloc, realloc, free)
File operations (read/write)
Dynamic array resizing
Basic data processing and filtering

🚀 Features
Create categories dynamically
Add books to categories
Automatic dynamic array resizing (capacity doubles when full)
List all categories and their books
Display the most expensive book in each category
Increase prices of books published before a given year
Save all data to text files
Load data automatically from files at startup
Proper memory deallocation before program exit

🧱 Project Structure
Library-Management-System/
├── main.c
├── Proje1.c
├── Proje1.h
├── Makefile
├── kategoriler.txt
├── kitaplar.txt
└── .vscode/

Key Files
main.c → Program execution and test flow
Proje1.c → Function implementations
Proje1.h → Struct definitions and function declarations
Makefile → Compilation instructions
kategoriler.txt → Category data storage
kitaplar.txt → Book data storage

🛠 Compilation
On Linux / macOS / WSL:
cd bp3_proje
make
This generates:
proje1
To clean object files and executable:
make clean

▶️ Running the Program
./proje1

💾 Data File Format
kategoriler.txt
Format: categoryName;categoryCode
Example:
Novel;101
Science;202

kitaplar.txt
Format: bookName;author;categoryCode;price;publicationYear
Example: Crime and Punishment;Dostoyevsky;101;50.00;1866
Clean Code;Robert C. Martin;202;75.00;2008


If the files do not exist, they will be created automatically.
If the files are empty, the program inserts sample data during execution.

🧠 Technical Details
Data Structures

The system uses two main structs:

typedef struct {
    char* kitapAdi;
    char* yazar;
    float fiyat;
    int basimYili;
} Kitap;

typedef struct {
    char* kategoriAdi;
    int kategoriKodu;
    Kitap* kitaplar;
    int kitapSayisi;
    int kapasite;
} Kategori;

Dynamic Memory Strategy
Initial book capacity per category: 2
When full → capacity doubles using realloc
All allocated memory is properly released using free

🔎 Functional Overview

KategoriOlustur() → Creates a category
KitapOlustur() → Creates a book
KitapEkle() → Adds book to category
KategorileriYazdir() → Lists all categories
KategorilerdekiEnPahaliKitabiYazdir() → Finds most expensive book per category
BelirliYildanOncekiKitaplarinFiyatiniGuncelle() → Updates prices
DiziyDosyayaYaz() → Saves data to files
DosyadanDiziyeAktar() → Loads data from files

📚 Concepts Practiced

Dynamic arrays in C
Pointer management
File parsing using fscanf
Memory safety considerations
Modular programming (header + source separation)

⚠️ Possible Improvements
Improved error handling for malloc and realloc
Input validation from user
Menu-driven interactive interface
Search functionality (by author/title)
Sorting (by price or year)
Binary file support for efficiency

👩‍💻 Author

Esmanur Oruç
Computer Engineering Student
