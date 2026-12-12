<div align="center">

# BANK MANAGEMENT SYSTEM

### Version 2.0 | Modern C++ • Database • Software Engineering

![C++17](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=cplusplus)
![SQLite](https://img.shields.io/badge/SQLite-Database-003B57?style=for-the-badge&logo=sqlite)
![OpenSSL](https://img.shields.io/badge/OpenSSL-Cryptography-721412?style=for-the-badge&logo=openssl)
![GitHub Actions](https://img.shields.io/badge/GitHub_Actions-CI-2088FF?style=for-the-badge&logo=githubactions)

[![Banking System CI](https://github.com/VIJAYSINGHH/bank-management-system-cpp/actions/workflows/banking-ci.yml/badge.svg)](https://github.com/VIJAYSINGHH/bank-management-system-cpp/actions/workflows/banking-ci.yml)

![Version](https://img.shields.io/badge/Version-2.0-blue)
![Status](https://img.shields.io/badge/Status-Active_Development-success)
![Platform](https://img.shields.io/badge/Platform-Console-orange)
![Purpose](https://img.shields.io/badge/Purpose-Educational-purple)

**A modern C++ banking simulation featuring persistent database storage, password hashing, transactional banking operations and automated testing.**

[Overview](#project-overview) •
[Features](#core-features) •
[Architecture](#system-architecture) •
[Installation](#getting-started) •
[Testing](#testing-and-continuous-integration) •
[Roadmap](#development-roadmap) •
[Developer](#developer)

</div>

---

## Project Overview

Bank Management System v2.0 is a console-based banking simulation developed using modern C++17, SQLite and OpenSSL.

Originally developed as an academic project focused on data structures and algorithms, the application has evolved into a database-driven software engineering project.

The system demonstrates practical implementation of authentication, account management, persistent transaction records, database transactions and continuous integration.

---

## Version 2.0 Highlights

| Component | Implementation |
| :--- | :--- |
| Programming Standard | Modern C++17 |
| Database | SQLite3 |
| Cryptography | OpenSSL |
| Authentication | Salted PBKDF2-HMAC-SHA256 |
| Financial Calculations | Integer-based monetary representation |
| Transaction Management | Atomic database transactions |
| Testing | Automated self-tests |
| Continuous Integration | GitHub Actions |
| Error Handling | C++ exception handling |

---

## Core Features

| Module | Functionality |
| :--- | :--- |
| Account Creation | Create persistent banking accounts |
| Authentication | Account number and password verification |
| Deposit | Add funds to an account |
| Withdrawal | Withdraw available funds |
| Fund Transfer | Transfer funds between accounts |
| Balance Inquiry | Display current account balance |
| Transaction History | View timestamped transaction records |
| Database Storage | Persist accounts and transactions |
| Input Validation | Validate account numbers and amounts |
| Error Handling | Handle invalid banking operations |
| Automated Testing | Execute built-in self-tests |

---

## Technology Stack

| Technology | Purpose |
| :--- | :--- |
| C++17 | Core application development |
| SQLite3 | Persistent relational database |
| OpenSSL | Password hashing and random salt generation |
| SQL | Database queries and transactions |
| GCC | Compilation |
| Git | Distributed version control |
| GitHub | Source code management |
| GitHub Actions | Automated build and testing |
| Markdown | Technical documentation |

---

## System Architecture

```mermaid
flowchart TD
    A[Console User Interface] --> B[Application Controller]
    B --> C[Authentication]
    B --> D[Account Management]
    B --> E[Transaction Processing]
    C --> F[OpenSSL Cryptography]
    C --> G[SQLite Database]
    D --> G
    E --> H[Atomic Transaction Layer]
    H --> G
    G --> I[Accounts Table]
    G --> J[Transaction Ledger]
```

The architecture illustrates the logical responsibilities within the current single-file implementation.

---

## Database Design

```mermaid
erDiagram
    ACCOUNTS ||--o{ LEDGER : records

    ACCOUNTS {
        integer id PK
        text name
        text salt
        text hash
        integer balance
    }

    LEDGER {
        integer id PK
        integer account FK
        text type
        integer amount
        integer peer
        text created
    }
```

### Database Capabilities

- Persistent account storage
- Timestamped transaction records
- Foreign key enforcement
- Prepared SQL statements
- Balance constraints
- Atomic transaction processing
- Transaction rollback on failure

The application automatically creates a local `bank.db` database when executed.

---

## Security Implementation

The application demonstrates several foundational security practices:

- PBKDF2-HMAC-SHA256 password hashing
- 600,000 hashing iterations
- Randomly generated password salts
- Constant-time password hash comparison
- Parameterized SQL queries
- Input validation
- Transaction rollback
- Integer-based monetary calculations

### Security Limitations

This is an educational simulation, not a production banking application.

Password input is currently visible in the console. Database encryption, multi-factor authentication, role-based access control and comprehensive security auditing are not implemented.

Use fictional account information and demonstration passwords only.

---

## Project Structure

```text
bank-management-system-cpp/
|
|-- .github/
|   |-- workflows/
|       |-- banking-ci.yml
|
|-- bank_management_system.cpp
|-- README.md
```

The `bank.db` file is generated locally during normal application execution.

---

## Getting Started

### Prerequisites

- C++17-compatible compiler
- SQLite3 development libraries
- OpenSSL development libraries
- Git

### Clone Repository

```bash
git clone https://github.com/VIJAYSINGHH/bank-management-system-cpp.git
cd bank-management-system-cpp
```

### Install Dependencies — Ubuntu / WSL

```bash
sudo apt-get update
sudo apt-get install -y g++ libsqlite3-dev libssl-dev
```

### Compile Application

```bash
g++ -std=c++17 -Wall -Wextra bank_management_system.cpp -o banking_system -lsqlite3 -lcrypto
```

### Run Application

```bash
./banking_system
```

### Run Automated Self-Tests

```bash
./banking_system --test
```

Expected successful output:

```text
Self-tests passed
```

Windows users can use WSL with Ubuntu. Native Windows and macOS builds require appropriate compiler and dependency configuration and have not been validated by the current CI workflow.

---

## Application Workflow

```mermaid
flowchart TD
    A[Start Application] --> B[Main Menu]
    B --> C[Create Account]
    B --> D[Login]
    B --> E[Exit]
    C --> B
    D --> F{Valid Credentials?}
    F -->|No| B
    F -->|Yes| G[Banking Menu]
    G --> H[Deposit]
    G --> I[Withdrawal]
    G --> J[Fund Transfer]
    G --> K[Balance Inquiry]
    G --> L[Transaction History]
    G --> M[Logout]
    M --> B
```

---

## Testing and Continuous Integration

The project includes a GitHub Actions workflow for automated compilation and self-testing on Ubuntu.

```mermaid
flowchart LR
    A[Code Changes] --> B[GitHub Actions]
    B --> C[Checkout Source]
    C --> D[Install Dependencies]
    D --> E[Compile C++17]
    E --> F[Run Self-Tests]
    F --> G[Build Status]
```

### Automated Test Coverage

| Test Scenario | Coverage |
| :--- | :--- |
| Account Creation | Included |
| Valid Authentication | Included |
| Invalid Authentication | Included |
| Deposit | Included |
| Withdrawal | Included |
| Fund Transfer | Included |
| Insufficient Balance | Included |
| Invalid Recipient Rollback | Included |
| Decimal Amount Parsing | Included |

The self-tests use an in-memory SQLite database to avoid modifying normal account records.

### CI Configuration

- Ubuntu-based build environment
- Automatic dependency installation
- C++17 compilation
- Compiler warning flags
- Automated self-test execution
- Pull request validation

[View GitHub Actions](https://github.com/VIJAYSINGHH/bank-management-system-cpp/actions)

---

## Engineering Principles

- Modern C++ programming
- Object-oriented design
- Resource management using RAII
- Relational database design
- Transaction integrity
- Defensive programming
- Exception handling
- Version control
- Continuous integration
- Technical documentation

---

## Development Roadmap

### Phase 01 — Foundation

- [x] C++ banking simulation
- [x] Data structures and algorithms foundation
- [x] GitHub repository
- [x] Professional documentation

### Phase 02 — Advanced Engineering

- [x] Modern C++17
- [x] Object-oriented implementation
- [x] Exception handling
- [x] Resource management
- [ ] Multi-file modular architecture
- [ ] CMake build system

### Phase 03 — Database and Security

- [x] SQLite integration
- [x] Salted password hashing
- [x] OpenSSL integration
- [x] Fund transfer
- [x] Persistent transaction records
- [x] Atomic database transactions
- [ ] Role-based access control
- [ ] Comprehensive audit logging
- [ ] Database encryption

### Phase 04 — Testing and Automation

- [x] Automated self-tests
- [x] GitHub Actions CI
- [x] Pull request validation
- [ ] Expanded unit testing
- [ ] Static code analysis
- [ ] Cross-platform build validation

### Phase 05 — Future Expansion

- [ ] Graphical user interface
- [ ] Financial reporting dashboard
- [ ] REST API integration
- [ ] Advanced analytics
- [ ] Administrative dashboard

---

## Learning Outcomes

This project demonstrates practical exposure to:

- Modern C++ software development
- Relational databases and SQL
- Authentication and cryptography
- Financial transaction processing
- Software testing
- Continuous integration
- Git branching and pull requests
- Technical architecture
- Professional software documentation

---

## Version History

| Version | Description |
| :--- | :--- |
| v1.0 | Academic banking simulation using C++ and data structures |
| v2.0 | Modern C++17, SQLite, OpenSSL and automated CI testing |

---

## Developer

<div align="center">

### Vijay Bahadur Singh

**B.Tech Computer Science and Engineering — Generative AI**

Lovely Professional University

**Microsoft Certified | AI-900 | AZ-900**

[![GitHub](https://img.shields.io/badge/GitHub-Connect-181717?style=for-the-badge&logo=github)](https://github.com/VIJAYSINGHH)

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Connect-0077B5?style=for-the-badge&logo=linkedin)](https://www.linkedin.com/in/vijay-singh-a202292a6/)

**Software Engineering | Artificial Intelligence | Cloud Computing**

</div>

---

## Disclaimer

This repository is maintained for educational purposes, technical experimentation and professional skill development.

It is not intended for real financial transactions or production banking environments.

---

<div align="center">

### Engineering Today. Innovating Tomorrow.

**Designed and Developed by Vijay Bahadur Singh**
Test branch protection workflow.
</div>

