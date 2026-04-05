# 📊 Attendance Management System (C++)

## 📌 Overview

A console-based Attendance Management System built in C++ that allows users to manage student records efficiently. The system supports adding, updating, searching, deleting, and persisting attendance data using file handling.

---

## 🚀 Features

* Add student records (ID, Name, Date)
* Prevent duplicate IDs
* Mark attendance (Present / Absent)
* View all records
* Search by ID
* Delete records
* Attendance summary (Present vs Absent)
* Save & load data from file

---

## 🛠️ Tech Stack

* C++
* File Handling (`fstream`)
* Structures (`struct`)
* Console-based interface

---

## 📥 Clone the Repository

```bash id="clone1"
git clone https://github.com/your-username/attendance-management-system.git
cd attendance-management-system
```

---

## ⚙️ Build & Run

> ⚠️ Requires C++11 or later

### Compile:

```bash id="compile1"
g++ main.cpp -std=c++11 -o attendance
```

### Run:

```bash id="run1"
./attendance
```

---

## 📂 Project Structure

```id="struct1"
attendance-management-system/
│── main.cpp
│── attendance.txt   (auto-generated)
│── README.md
```

---

## 📋 Usage

1. Run the program
2. Choose options from menu
3. Add / manage records
4. Save before exiting

---

## 📄 Data Storage

Data is stored in:

```
attendance.txt
```

Format:

```id="format1"
ID|Name|Date|Status
```

---

## 🧠 Concepts Demonstrated

* File I/O operations
* Data structures (`struct`)
* Searching & validation
* Error handling (`try-catch`)
* Menu-driven system design

---

## ⚠️ Limitations

* Max 100 records
* Console-based UI
* Basic validation

---

## 🔮 Future Improvements

* Use dynamic arrays (`vector`)
* Add GUI or web version
* Improve validation
* Export to CSV/JSON

---

