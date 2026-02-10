---

## ⚠️ Important Note

For the programs to run correctly, place this repository inside:
C:\Users
 This is required because some programs use absolute file paths internally.

---

## 📝 Exercises Overview (65 Exercises)

The exercises cover a wide range of practical C++ programming concepts, with a strong focus on **date and time calculations**, **strings**, **file handling**, and **logic implementation**.

### 1️⃣ Number & Time Exercises
- Exercise01: Number to text conversion
- Exercise02-03: Leap Year calculations
- Exercise04: Print number of days, hours, minutes, and seconds in a year
- Exercise05-06: Print number of days, hours, minutes, and seconds in a month

### 2️⃣ Calendar & Date Order Exercises
- Exercise07: Day of the week order
- Exercise08: Month calendar
- Exercise09: Year calendar
- Exercise10: Number of days from the beginning of the year
- Exercise11: Get date from day order in year
- Exercise12: Date after adding days
- Exercise13: Is Date1 before Date2?
- Exercise14: Is Date1 equal to Date2?
- Exercise15: Check last month in year & last day in month

### 3️⃣ Date Increment & Decrement Exercises
- Exercise16: Increase date by one day
- Exercise17: Get difference in days
- Exercise18: Calculate age in days
- Exercise19: Handle negative date differences
- Exercise20-32: Increasing date exercises
- Exercise33-46: Decreasing date exercises

### 4️⃣ Date & Business Logic Exercises
- Exercise47-53: IsEndOfWeek, IsWeekend, IsBusinessDay, Days until end of week/month/year
- Exercise54: Calculate vacation days
- Exercise55: Calculate vacation return date
- Exercise56: Check if Date1 is after Date2
- Exercise57: Compare two dates
- Exercise58: Check if periods overlap
- Exercise59: Calculate period length in days
- Exercise60: Check if date is in period
- Exercise61: Count overlap days
- Exercise62: Validate date
- Exercise63-64: Convert date to string & string to date
- Exercise65: Format date

---

## 🏦 Projects

### 1️⃣ Bank Extension 2
Enhanced version of the original Bank system.

**Features:**
- User login system (`users.txt`) with username, password, and permissions
- Role-based access control
- Client management:
  - Add, Delete, Update, Find clients
- Transactions: deposit, withdraw, calculate total balances
- Admin account cannot be deleted
- **Manage Users**:
  - Add new user
  - Delete user (except Admin)
  - Update password and permissions
  - Search for users
- Console-based application with secure menu access:
  - Access Denied screen for unauthorized actions

**Data Storage:**
- Client and user data stored in text files
- Fields separated by `#//#`

---

### 2️⃣ ATM System
Console-based ATM simulation for clients.

**Login:**
- Clients enter `AccountNumber` and `PinCode`

**Main Menu Options:**
1. **Quick Withdraw**  
   - Predefined amounts: 20, 50, 100, 200, 400, 600, 800, 1000  
   - Balance checked and updated after withdrawal
2. **Normal Withdraw**  
   - User enters custom amount (must be multiple of 5)  
   - Balance checked before processing
3. **Deposit**  
   - User enters amount to deposit  
   - File updated accordingly
4. **Check Balance**  
   - Display current balance
5. **Logout**  
   - Return to login screen

**Data Storage:**
- Shares the same `clients.txt` file as Bank Extension 2
- Structured text format with `#//#` separator

---

## 📅 Completion
February 2026

✍️ **Author:** AboubakerDev
---

## ⭐ Key Skills Demonstrated
- File handling (create, read, update, delete)
- Authentication and authorization
- Role-based access control
- Transaction processing
- Console application design
- Structured data storage
- Multi-project system integration
