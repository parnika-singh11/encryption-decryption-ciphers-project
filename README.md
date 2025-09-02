# encryption-decryption-ciphers-project
C++ implementation of Caesar, Vigenère, ZigZag and XOR ciphers for encryption and decryption.

# Encryption & Decryption Program

This project implements basic encryption and decryption algorithms in **C++**, created as a collaborative project.  
Currently, the program supports:
- **Caesar Cipher**
- **Vigenère Cipher**
- **ZigZag Cipher**
- **XOR Cipher**

## Features
- **Multiple Cipher Support**
  Encrypt and decrypt text or files using:
  - Caesar Cipher (shift-based substitution)
  - Vigenère Cipher (keyword-based substitution)
  - ZigZag Cipher (transposition-based scrambling)
  - XOR Cipher (bitwise encryption)

- **File Encryption & Decryption**
    - Encrypt any text file, generating .enc (encrypted) and .dec (decrypted) versions.
    - Secure storage of user credentials, chosen cipher, and keys in a CSV file.

- **Password & Security Question System**
    - Each user sets a username, password, and security question/answer for recovery.
    - Forgot-password recovery is supported via the stored security question.

- **Logging System**
    - Every action (encryption, decryption, password recovery attempt) is written to a log.txt file with timestamps.

- **Interactive Menu**
  Console-based menu for easy navigation:
    - Encrypt a file
    - Decrypt a file
    - Encrypt/Decrypt custom text input
    - Learn about the algorithms used
- **Random Algorithm Option**
    - Users can either choose an algorithm or let the program randomly select one.

## How to Run
- Clone this repository
  ```
  git clone https://github.com/parnika-singh11/encryption-decryption-ciphers-project.git
-  Navigate to project folder
  ```
  cd encryption-decryption-ciphers-project
  ```
-  Compile the program
  ```
  g++ project.cpp -o cipher
  ```
-  Run the executable
  ```
  ./cipher
  ```
 ## Contributors
- Parnika Singh
- Pranjali Singh
