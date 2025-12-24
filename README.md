# Custom Encryption–Decryption System in C

A terminal-based encryption–decryption program written in **C**, using a **custom substitution cipher** with user-defined keys.

This project was built as a learning exercise to understand string handling, validation logic, file I/O, and complete program flow in C.

---

## Features

- User-defined **alphabet (26 chars)** and **numeric (10 digits)** keys  
- Strong key validation (no duplicates, full permutation required)  
- Case-preserving encryption and decryption  
- File I/O support to **save and load keys automatically**  
- Defensive checks when encryption/decryption is attempted without a key  
- Menu-driven terminal interface  

---

## How It Works

- Users provide a valid permutation key for alphabets and digits  
- Characters are substituted based on the key mapping  
- Decryption reverses the mapping using the same key  
- Keys are stored in a file and loaded automatically on program restart  
