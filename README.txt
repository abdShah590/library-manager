Library Manager v1.2.1
======================
Extract the ZIP before running the program. No installation is needed.

Windows x64 package
  Open PowerShell in this folder and type .\library.exe

Linux x86-64 package
  In this folder, run chmod +x library and then ./library

Menu
  1  Add a book with a unique positive integer ID, a title and an author.
  2  Display all books and their availability.
  3  Search by ID.
  4  Issue a book if it is available.
  5  Return a book if it was issued.
  0  Exit. The catalogue is stored in memory and is cleared on exit.

Example
  Add ID 17, The Hobbit, J. R. R. Tolkien. Issue 17, then search for 17.
  The status should be Issued. Return 17 and display all books to see Available.

Build from source
  g++ -std=c++17 -O2 main.cpp -o library
  For Windows use -o library.exe and MinGW-w64.
