<div align="center">

![Murli Bank Banner](screenshots/banner.png)

# 🏦 Murli Bank — Bank Management System

### A Complete Banking System in C Language — Last Year Project

![C Language](https://img.shields.io/badge/Language-C-blue?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-green?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Mac-lightgrey?style=flat-square)
![Status](https://img.shields.io/badge/Status-Working-brightgreen?style=flat-square)
![Bank](https://img.shields.io/badge/Bank-Murli%20Bank-orange?style=flat-square)

**Made with ❤️ by Murli Bangre — Founder, Murli Bank**

</div>

---

## 📑 Table of Contents

- [📌 About Murli Bank](#-about-murli-bank)
- [✨ Features](#-features)
- [📸 Screenshots / Preview](#-screenshots--preview)
- [🛠️ Tech Stack Used](#️-tech-stack-used)
- [📁 Project Structure](#-project-structure)
- [🚀 How to Compile & Run](#-how-to-compile--run)
- [📖 How to Use (Step by Step)](#-how-to-use-step-by-step)
- [💾 How File Handling Works](#-how-file-handling-works-here)
- [🔑 Important Rules in Murli Bank](#-important-rules-in-murli-bank)
- [🎓 Viva / Exam Points](#-viva--exam--important-points-to-remember)
- [🔮 Future Scope](#-future-scope-what-can-be-added)
- [❓ Common Problems & Solutions](#-common-problems--solutions)
- [👨‍💻 Author](#-author)
- [📄 License](#-license)

---

## 📌 About Murli Bank

**Murli Bank** is a complete console-based Bank Management System written in pure C language. I (Murli) made this for my last year project to understand how real banking operations work — account opening, deposit, withdrawal, transfer, and how data is saved permanently using **File Handling**.

Earlier I was using only arrays and everything used to get lost when I closed the program. So in this project I added proper file handling with binary files (`accounts.dat` and `transactions.dat`), so all data stays safe even after closing the program. Next time you run it, all your old accounts will be there.

The code is written in a very simple and easy-to-understand way. Every important part has comments so that anyone can read and understand it, especially during viva. I tried to make the UI colorful and clean using ANSI color codes so it doesn't look boring like normal console programs.

**Special thing about Murli Bank:** All account numbers start from **985900** series. And yes — **Murli (Founder) has the highest balance in the bank**, as it should be! 😎

---

## ✨ Features

- ✅ **Create New Account** — Savings / Current with auto-generated account number (985900, 985901...)
- ✅ **Deposit Money** — Add cash to any account
- ✅ **Withdraw Money** — With PIN verification for security
- ✅ **Transfer Money** — Send money from one account to another
- ✅ **Check Balance** — View complete account details
- ✅ **View All Accounts** — See full list with total bank balance
- ✅ **Search Account** — By account number or by customer name
- ✅ **Update Account** — Change name, phone, address or PIN
- ✅ **Close Account** — Delete account (only if balance is zero)
- ✅ **Transaction History** — Mini statement of all transactions
- ✅ **Calculate Interest** — 4% per annum for Savings account
- ✅ **File Handling** — Data saved permanently in `.dat` files
- ✅ **PIN Security** — 4-digit PIN for withdrawal & transfer
- ✅ **Colorful UI** — Clean menu with colors, easy to use
- ✅ **Demo Accounts** — Murli Bank comes with 4 ready accounts (Murli has highest balance!)

---

## 📸 Screenshots / Preview

### 1. Main Menu — Murli Bank
![Main Menu](screenshots/main-menu.png)

### 2. All Accounts List — Murli Bangre (Highest Balance)
![All Accounts](screenshots/all-accounts.png)

### 3. Check Balance — Murli Bangre (985900)
![Check Balance](screenshots/balance-check.png)

### 4. Create New Account
![Create Account](screenshots/create-account.png)

### 5. Transaction History (Mini Statement)
![Transaction History](screenshots/transaction-history.png)

---

## 🛠️ Tech Stack Used

| Technology | Purpose |
|------------|---------|
| **C Language (C99)** | Main programming language |
| **GCC Compiler** | To compile the program |
| **File Handling** | To save data permanently |
| **Structures** | To store account & transaction data |
| **Arrays** | To store multiple accounts |
| **Functions** | To make code modular and reusable |
| **ANSI Color Codes** | For beautiful colorful UI |

---

## 📁 Project Structure

```
Bank_Management_System/
│
├── bank_management.c      <-- Main program (all code is here)
├── Makefile               <-- For easy compilation (optional)
├── README.md              <-- Project documentation
├── LICENSE                <-- MIT License
├── .gitignore
│
├── screenshots/
│   ├── banner.png
│   ├── main-menu.png
│   ├── all-accounts.png
│   ├── create-account.png
│   ├── balance-check.png
│   └── transaction-history.png
│
├── accounts.dat           <-- Created automatically (stores accounts)
└── transactions.dat       <-- Created automatically (stores history)
```

> **Note:** `accounts.dat` and `transactions.dat` files are created automatically when you run the program first time. Don't delete them if you want to keep your data. Delete them only if you want a fresh start.

---

## 🚀 How to Compile & Run

### Option 1: Using GCC (Linux / Mac / Windows with MinGW)

**Step 1:** Open terminal in the project folder

**Step 2:** Compile the program
```bash
gcc bank_management.c -o bank_management
```

**Step 3:** Run the program
```bash
./bank_management
```

On Windows, run `bank_management.exe` instead.

### Option 2: Using Makefile (Easy Way)

```bash
make        # to compile
make run    # to compile + run
make clean  # to remove compiled file
```

### Option 3: Using VS Code

1. Open the folder in VS Code
2. Open `bank_management.c`
3. Press `Ctrl + `` ` to open terminal
4. Run the same gcc command above
5. Or install **C/C++ Extension** and press `Ctrl + F5` to run

### Option 4: Using Code::Blocks / Dev-C++

1. Open Code::Blocks
2. Create new empty project → add `bank_management.c`
3. Click **Build → Build and Run** (or press `F9`)

---

## 📖 How to Use (Step by Step)

When you run the program, you will see the Murli Bank main menu:

```
======================================================================
                             MURLI BANK
                       Bank Management System
                        (Last Year Project)
======================================================================
  Welcome to Murli Bank! | Founder: Murli Bangre
  Total Accounts in System : 4
----------------------------------------------------------------------
  MAIN MENU
   1. Create New Account          7. Search Account
   2. Deposit Money               8. Update Account Details
   3. Withdraw Money              9. Close / Delete Account
   4. Transfer Money             10. Transaction History (Statement)
   5. Check Balance              11. Calculate Interest
   6. View All Accounts          12. Save & Exit
----------------------------------------------------------------------
  Enter your choice :
```

### Demo Accounts (Ready to Use)

Murli Bank comes with 4 demo accounts on first run. **PIN for all demo accounts is `1234`.**

| Account No | Name | Type | Balance | Phone |
|------------|------|------|---------|-------|
| **985900** | **Murli Bangre (Founder)** | Savings | **Rs.98,59,000** ⭐ Highest | 9859000000 |
| 985901 | Rahul Sharma | Savings | Rs.25,000 | 9876543210 |
| 985902 | Priya Patel | Savings | Rs.18,000 | 8765432109 |
| 985903 | Amit Kumar | Current | Rs.32,000 | 7654321098 |

> Murli has the highest balance — Founder ka bank hai bhai! 😎

### Demo Walkthrough (Try This First)

**1. Check Murli's balance (Option 5)**
```
Enter Account Number : 985900
```
✅ Shows Murli's details with balance Rs.98,59,000

**2. Create a new account (Option 1)**
```
Enter Customer Name : Test User
Select Account Type : 1 (Savings)
Enter Mobile Number : 9998887776
Enter Address : Test Address
Set 4-Digit PIN : 4321
Enter Initial Deposit : 10000
```
✅ Account created! Your account number will be **985904**. Note it down.

**3. Deposit money (Option 2)**
```
Enter Account Number : 985901
Enter Deposit Amount : 5000
```
✅ Rahul's new balance = Rs.30,000

**4. Withdraw money (Option 3)**
```
Enter Account Number : 985901
Enter PIN : 1234
Enter Amount : 5000
```
✅ New balance = Rs.25,000

**5. Transfer money (Option 4)**
```
Enter Sender Account Number : 985900
Enter Sender PIN : 1234
Enter Receiver Account Number : 985901
Enter Transfer Amount : 10000
```
✅ Murli → Rahul transfer done!

**6. View transaction history (Option 10)**
```
Enter Account Number : 985900
```
✅ Shows all deposits, withdrawals, transfers with date & balance

**7. Exit (Option 12)**
```
Thank you for using Murli Bank!
All your data has been saved successfully.
```
✅ Next time you run, all accounts will still be there!

---

## 💾 How File Handling Works Here

This was the most important part of my project. Let me explain simply:

- When you create an account or do any transaction, the program **saves data into binary files** using `fwrite()`.
- When program starts, it **loads data from files** using `fread()` in `loadData()` function.
- Two files are used:
  - `accounts.dat` — stores all account details (name, balance, PIN, etc.)
  - `transactions.dat` — stores all transaction history
- Data is saved **after every operation**, so even if you close the program suddenly, your data is safe.
- If files don't exist (first run), program creates **4 demo accounts automatically** including Murli's account (985900) with highest balance. That's normal.

**Why binary file?** Because it's faster and more secure than text file. Data is stored in binary format, not readable directly — just like real banking software.

---

## 🔑 Important Rules in Murli Bank

| Rule | Reason |
|------|--------|
| Account numbers start from **985900** | Murli Bank series |
| Minimum balance for Savings = **Rs.500** | Same as real banks |
| PIN required for Withdrawal & Transfer | Security |
| Account can be closed only if balance = **Rs.0** | Safety — withdraw all money first |
| Interest rate = **4% per year** (Savings only) | Current account gets no interest |
| Max accounts = **100** | Array size limit (can be increased) |
| **Murli has highest balance** | Founder ka bank hai! ⭐ |

---

## 🎓 Viva / Exam — Important Points to Remember

If teacher asks in viva, these are the key concepts used:

1. **Structure (`struct`)** — Used to store account details in one place. Two structures: `Account` and `Transaction`.

2. **File Handling** — `fopen()`, `fread()`, `fwrite()`, `fclose()` used for permanent data storage. Binary mode (`"rb"` / `"wb"`) is used.

3. **Arrays** — `accounts[100]` stores all accounts, `transactions[1000]` stores history.

4. **Functions** — Every operation is a separate function (`createAccount()`, `depositMoney()`, etc.) — this makes code clean and easy to maintain.

5. **Pointer & String Functions** — `strcpy()`, `strcmp()`, `strstr()`, `strlen()` used for name/address handling.

6. **Time Functions** — `time()`, `localtime()`, `strftime()` used to get current date-time for transactions.

7. **Search Algorithm** — Linear search is used in `findAccount()` to find account by number.

8. **Sorting / Shifting** — When deleting account, all later accounts are shifted left by one position.

9. **Validation** — Checks for negative amount, insufficient balance, wrong PIN, invalid account number, etc.

10. **Modular Programming** — Main function only controls menu, all logic is in separate functions.

11. **Auto Account Number** — `generateAccountNumber()` finds max number and adds 1. Starts from 985900.

---

## 🔮 Future Scope (What Can Be Added)

- Login system for admin & customer separately
- Database (MySQL) instead of files for large data
- GUI version using GTK / Qt
- ATM card number & CVV
- Loan management module
- PDF statement generation
- Email / SMS notification on transaction

---

## ❓ Common Problems & Solutions

**Q1. Program shows "TERM environment variable not set"**
> This is just a warning from `clear` command in some Linux terminals. Program will still work fine. You can ignore it.

**Q2. I deleted .dat files by mistake, all data gone?**
> Yes, data is stored in those files. That's why don't delete them. If you want fresh start, then delete them intentionally. Demo accounts will come back automatically.

**Q3. Account number is not found?**
> Check the number again. Account numbers start from 985900. Use Option 6 (View All Accounts) to see all numbers.

**Q4. Cannot close account?**
> Account can be closed only if balance is zero. Withdraw all money first using Option 3.

**Q5. Wrong PIN error?**
> PIN for demo accounts is `1234`. For new accounts, PIN is set at creation time. You can change PIN anytime using Option 8.

**Q6. How to reset everything?**
> Delete `accounts.dat` and `transactions.dat` files, then run program again. Murli Bank demo accounts will be created fresh.

**Q7. Who has the highest balance?**
> Murli (985900) with Rs.98,59,000 — Founder ka bank hai! ⭐

---

## 👨‍💻 Author

**Murli Bangre**
- Founder, Murli Bank 🏦
- BCA / B.Tech — Computer Science (Last Year)
- GitHub: [Murli-B](https://github.com/Murli-B)

> This project was made for learning purpose. Feel free to use it, modify it, or take inspiration for your own project. If you found it helpful, please ⭐ the repo!

---

## 📄 License

This project is open source under **MIT License** — see the [LICENSE](LICENSE) file for details. You can use it for your college project, viva preparation, or learning.

---

<div align="center">

**⭐ If this project helped you, please give it a star! ⭐**

*Made with C, File Handling & lots of chai ☕ — Team Murli Bank*

---

### 🏦 Murli Bank — Apna Bank, Apni Pehchan

*Account No. 985900 se shuru, bharosa hamesha ke liye.*

</div>
