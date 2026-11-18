# 🏥 Agha Khan University Hospital Management System

A comprehensive, console-based Hospital Management System built entirely in C++. This project was developed as a 1st-semester foundational project to demonstrate core programming concepts such as Object-Oriented structures, File Handling, Data Structures (Maps, Vectors), and interactive terminal UI.

## ✨ Features

* **🧑‍⚕️ Smart Disease Consultation:** An interactive diagnostic system that evaluates patient symptoms through a Q&A format and prescribes appropriate medications, dosages, and timings for over 20+ diseases (e.g., Diabetes, Typhoid, Dementia, Asthma).
* **📂 Patient Record Management:** Persistent data storage using C++ File Handling (`patientDatabase.txt`). It permanently tracks patient demographics, visit counts, previous diseases, and doctors consulted.
* **📅 Appointment Scheduling:** A dynamic booking system that maps specific diseases to specialized doctors (Cardiologists, Neurologists, etc.) and manages available vs. booked time slots.
* **💳 Payment Gateway Simulation:** A detailed checkout terminal supporting multiple payment methods, including Cash, Bank Transfers, Credit/Debit Cards, and Mobile Wallets (JazzCash/EasyPaisa) with simulated input validation.
* **🎨 Rich Console UI:** Utilizes ANSI escape codes and Windows API to create a beautifully color-coded, structured, and easy-to-read command-line interface.

## 🛠️ Technologies Used

* **Language:** C++
* **Standard Template Library (STL):** `std::map`, `std::vector`, `std::string`
* **File I/O:** `<fstream>` for persistent data storage
* **Threading/Time:** `<thread>` and `<chrono>` for realistic system delays and loading simulations
* **System Libraries:** `<windows.h>` for enabling Virtual Terminal Processing (ANSI colors) on Windows.

Patient records are stored locally in `patientDatabase.txt`. This file is excluded from Git; do not commit real patient data.

## 🚀 How to Run

### Prerequisites
* A C++ compiler installed on your system (e.g., MinGW/GCC).
* Windows Operating System (required for `windows.h` color rendering).

### Installation & Execution
1. Clone this repository or download the source code.
2. Open your terminal or command prompt and navigate to the project directory.
3. Compile the C++ file using the following command:
   ```bash
   g++ project.cpp -o hospital_system.exe
