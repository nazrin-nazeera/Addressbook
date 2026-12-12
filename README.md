# Address Book

A simple command-line Address Book application developed in C. It allows users to manage contact details through a menu-driven interface.

## Features

- Create, search, edit, and delete contacts.
- List all saved contacts.
- Search contacts by name, phone number, or email.
- Validate contact details and prevent duplicate phone numbers and email addresses.
- Load and save contact records using `contacts.txt`.

## Getting Started

### Prerequisites

- GCC compiler
- Linux terminal or WSL

### Compile and Run

**Compile the source files:**

```bash
gcc main.c contact.c file.c populate.c
```

**Run the program:**

```bash
./a.out
```

Make sure `contacts.txt` is in the project directory if you want to load existing contacts.

## Menu

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save and Exit

## Built With

- C
- GCC
- VS Code with WSL Ubuntu