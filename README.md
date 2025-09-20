# Vaccine Appointment System: Patient Management with C

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![C Standard](https://img.shields.io/badge/C-C99-blue.svg)](https://en.wikipedia.org/wiki/C99)

This project implements a **Vaccine Appointment System** written in C, designed to manage patient registrations, prioritize appointments based on age and medical conditions, and track vaccine availability. The system features user authentication, data persistence via file storage, and a console-based interface for administrative tasks such as adding, editing, searching, and managing patient records.

The project is ideal for learning file handling, data sorting, and user input validation in C, as well as for those interested in developing simple healthcare management systems.

## 🎯 Project Overview

This project provides a console-based system for managing vaccine appointments with the following functionality:
- **User Authentication**: Supports signup and signin for IT administrators with password-protected access.
- **Patient Management**: Add, edit, and search patient records (name, ID, age, medical conditions).
- **Appointment Scheduling**: Assigns time slots (5-minute intervals starting at 8:00) based on priority (age and conditions).
- **Vaccine Tracking**: Monitors remaining vaccine doses with a configurable capacity.
- **Settings**: Adjusts age priority and vaccine capacity, with automatic purging of ineligible patients.
- **Data Persistence**: Stores user and patient data in binary files (`IT_INFO.dat`, `Persons.dat`, `Settings.dat`).

Key features:
- Prioritization of patients based on age and medical conditions (diabetes, heart disease).
- Robust input validation for usernames, passwords, and ID codes.
- Sorting patients by age and condition count for optimized appointment scheduling.
- Console interface with clear menus and error/info messages.

The system was tested with sample patient data, supporting up to 144 patients and 10 IT users, with efficient file I/O and sorting.

## 🚀 Features

- **Authentication**:
  - Signup with unique username and password confirmation.
  - Signin with limited attempts (3) and timeout mechanism.
- **Patient Management**:
  - Add patients with name, ID, age, and medical conditions.
  - Edit patient details (name, age, conditions).
  - Search by last name, ID, or age.
- **Appointment System**: Automatic time slot assignment (e.g., 08:00, 08:05) based on priority.
- **Vaccine Management**: Track and update vaccine capacity (default: 70 doses).
- **Settings**: Configure age limit and vaccine capacity, with automatic patient purging if below age limit.
- **Data Storage**: Binary file storage for users, patients, and settings.

| Feature | Description | Supported |
|---------|-------------|-----------|
| Authentication | Signup/Signin for IT users | ✅ |
| Patient Management | Add/Edit/Search patients | ✅ |
| Appointment Scheduling | Prioritized time slots | ✅ |
| Vaccine Tracking | Monitor and update capacity | ✅ |
| Settings | Age limit and capacity configuration | ✅ |
| Data Persistence | Binary file storage | ✅ |

## 📋 Prerequisites

- C compiler (e.g., GCC) supporting C99 or later
- Windows OS (due to `windows.h` usage for `Sleep` and `system("cls")`)
- No external libraries required (uses standard C libraries: `stdio.h`, `string.h`, `stdbool.h`, `stdlib.h`, `ctype.h`)

### Installation

1. Clone the repository:
   ```
   git clone https://github.com/yourusername/vaccine-appointment-system.git
   cd vaccine-appointment-system
   ```

2. Compile the program using a C compiler (e.g., GCC):
   ```
   gcc main_final.c -o vaccine_system
   ```

3. Run the executable:
   ```
   ./vaccine_system
   ```

4. Ensure the following files are writable in the project directory:
   - `IT_INFO.dat` (user credentials)
   - `Persons.dat` (patient records)
   - `Settings.dat` (age limit and vaccine capacity)

## 🗂️ Project Structure

```
vaccine-appointment-system/
├── main_final.c          # Main program with all logic
├── IT_INFO.dat           # Binary file for IT user data
├── Persons.dat           # Binary file for patient data
├── Settings.dat          # Binary file for settings
├── requirements.txt      # Empty (no external dependencies)
├── README.md             # This file!
└── LICENSE               # MIT License
```

## 🔧 Usage

### 1. Run the Program
Compile and run the program:
```bash
gcc main_final.c -o vaccine_system
./vaccine_system
```

### 2. Authentication
- **Signup**: Choose to create a new account, enter a unique username and matching passwords.
  - Example:
    ```
    Do you already have an account? (Y/N): N
    Enter your username: admin1
    Enter your password: pass123
    Enter your password again: pass123
    you are signed up successfully!
    Your id is: 1
    ```
- **Signin**: Enter existing username and password (3 attempts allowed).
  - Example:
    ```
    Do you already have an account? (Y/N): Y
    Please enter your username: admin1
    Please enter your password: pass123
    login was successfull!
    ```

### 3. Main Menu
After login, select from:
```
Select an option:
    1-Add a new person
    2-Edit info of registered person
    3-Search
    4-View vaccine queue
    5-Change age priority
    6-Vaccine statiscal
    7-Change password
    8-Exit
```
- **Add Person**: Enter patient details (name, ID, age, conditions); time slot auto-assigned.
- **Edit Person**: Modify patient details by ID.
- **Search**: Find patients by last name, ID, or age.
- **View Queue**: Display all patients with their appointment times.
- **Change Age Priority**: Update minimum age and purge ineligible patients.
- **Vaccine Statistics**: View or add to vaccine capacity.
- **Change Password**: Update user password.
- **Exit**: Save data and close.

### 4. Example Interaction
```
Select an option: 1
Enter firstname: John
Enter lastname: Doe
Enter ID code: 12345678901
Enter age: 65
history of diabetes? (Y/N): Y
history of heart disease? (Y/N): N
patient is created.
** appointment at: 08:00 **
```

### 5. Output
- **Console**: Displays menus, prompts, patient details, and error/info messages.
- **Files**: Saves user, patient, and settings data to `IT_INFO.dat`, `Persons.dat`, and `Settings.dat`.

## 📈 Results & Performance

- **Efficiency**: Handles up to 144 patients and 10 IT users with quick file I/O and sorting (`qsort`).
- **Accuracy**: Validates inputs (unique usernames/IDs, age limits) and prioritizes patients correctly.
- **Usability**: Clear prompts and error messages enhance user experience.

Challenges:
- Limited to Windows due to `windows.h` usage; cross-platform support requires modification.
- No GUI; future enhancements could add a graphical interface.
- Fixed array sizes (144 patients, 10 users) limit scalability.

## 🤝 Contributing

Contributions welcome! Fork the repo, create a feature branch, and submit a PR. Focus areas:
- Add cross-platform support (replace `windows.h` with portable alternatives).
- Implement a GUI (e.g., using SDL or Qt).
- Support dynamic array sizes for patients and users.
- Add advanced search filters (e.g., by medical conditions).

## 📞 Authors & Acknowledgments

- **Primary Developer**: [Amirreza Amirshahi] – [amirreza2002amirshahi@gmail.com](mailto:amirreza2002amirshahi@gmail.com)
- Thanks to the C programming community for robust standard libraries.
- Inspired by healthcare management systems and scheduling algorithms.



---

*Last Updated: September 19, 2025*  
*Stars: ⭐ Help us reach 100!*