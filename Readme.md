# Hotel Menu Management System

A C++ desktop app for managing a restaurant menu and placing orders. It uses raylib for the graphical interface.

## Features

- Add menu items and save them in `menu.txt`
- Browse Pizza, Cakes, Pasta, and Rice categories
- Click a dish to add it to an order
- Use **+** or **−** to change quantities, or **Remove** to delete a dish
- Calculate the order total and place the order
- View order and sales totals on the dashboard and Reports page

## Requirements

- C++17 compiler (`g++`)
- raylib
- Git Bash or MSYS2 UCRT64 terminal on Windows

## Build and run

Open Git Bash in the project folder and run:

```bash
g++ -std=c++17 main.cpp -o HotelMenu.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./HotelMenu.exe