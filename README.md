BMI Calculator System (C + MySQL)

A console-based Body Mass Index (BMI) Calculator developed in C and integrated with a MySQL relational database using the libmysql C API. The application allows users to calculate their BMI, classify health categories, compare weight against a 45 kg baseline, and store/retrieve user records directly in MySQL.

Features
Separate Calculate & Save Workflows: Quickly calculate BMI without saving, or save complete entries directly to the MySQL database.
Demographic Inputs: Captures user name, age, gender, height, and weight.
BMI Categorization: Automatically classifies results into Underweight, Normal, Overweight, or Obese.
Baseline Weight Comparison: Compares the entered weight against a 45 kg reference baseline and displays the difference.
Database Persistence: Stores and retrieves historical BMI records via MySQL Workbench.
Tech Stack

Language: C

Database: MySQL Server / MySQL Workbench
Connector: MySQL C API (mysql.h, libmysql.dll)
Compiler & IDE: GCC, Visual Studio Code

Database Setup

Run the following SQL script in MySQL Workbench before compiling the program:
CREATE DATABASE IF NOT EXISTS bmi_db;
USE bmi_db;

CREATE TABLE IF NOT EXISTS bmi_records (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    age INT NOT NULL,
    gender VARCHAR(10) NOT NULL,
    height FLOAT NOT NULL,
    weight FLOAT NOT NULL,
    bmi FLOAT NOT NULL,
    category VARCHAR(30) NOT NULL,
    weight_diff_from_45 FLOAT NOT NULL,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);


Update the MySQL host, username, password, and database name inside bmi_calculator.c to match your local MySQL configuration.

Prerequisites
GCC Compiler (MinGW / MSYS2 on Windows)
MySQL Server & MySQL C Connector (include and lib folders)
libmysql.dll placed in the same directory as the compiled executable
Compilation & Execution
Compile the program using GCC by linking the MySQL include and library paths:
gcc bmi_calculator.c -o bmi_calculator.exe -I"C:/Program Files/MySQL/MySQL Server/include" -L"C:/Program Files/MySQL/MySQL Server/lib" -lmysql

Run the executable:

./bmi_calculator.exe


Project Structure

BMI-Calculator-C-MySQL/
├── bmi_calculator.c     # Main C source file with BMI logic & MySQL queries
├── libmysql.dll         # MySQL runtime library (Windows)
└── README.md            # Project documentation

Usage
Launch the application from the terminal
Choose an option from the console menu:
Calculate BMI: Enter height and weight for an instant BMI result and 45 kg baseline comparison.
Calculate & Save Record: Enter name, age, gender, height, and weight to compute and store the record in MySQL.
View Saved Records: Fetch and display previously saved entries from the database.
