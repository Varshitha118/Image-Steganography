🔐 Image Steganography in C

A simple and efficient Image Steganography tool developed in C that allows users to hide and extract secret messages inside image files securely. This project demonstrates concepts of file handling, bit manipulation, and data security.

## 🚀 Features

- 🔒 Encode secret message into an image
- 🔍 Decode hidden message from image
- 📁 Works with BMP image format
- ⚡ Fast and lightweight implementation
- 🧠 Uses Least Significant Bit (LSB) technique

## 🛠️ Technologies Used

- C Programming
- File Handling
- Bitwise Operations

## 📂 Project Structure
- ├── encode.c
- ├── decode.c
- ├── common.h
- ├── main.c
- ├── beautiful.bmp
- ├── stego.bmp
- └── README.md

## ⚙️ How It Works

The program modifies the Least Significant Bits (LSB) of image pixels
Secret data is embedded without visibly changing the image
The same process is reversed to retrieve the hidden message

## ▶️ How to Run
'''bash

1. Encode Message
./a.out -e beautiul.bmp secret.txt
2. Decode Message
./a.out -d stego.bmp

## Example
- Input: beautiful.bmp and secret.txt
- Output: stego.bmp (contains hidden message)
- Decoded Output: Displays the secret message (decoded.txt)
