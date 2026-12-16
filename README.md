# Library Manager

A C++17 console catalogue for a small lending desk. Each book has a positive
integer ID, a title, an author and an availability flag. The catalogue lasts
until the program exits.

## Build and run

```sh
g++ -std=c++17 -Wall -Wextra -O2 main.cpp -o library
./library
```

For Windows with MinGW, use `-o library.exe` and start `.\library.exe` in PowerShell.

## Using the catalogue

Choose **1** to add a book and **2** to list all entries. IDs must be unique.
Titles and authors can contain spaces. Choose **0** to exit.

Choose **3** and enter an ID to see one book and its current status.
