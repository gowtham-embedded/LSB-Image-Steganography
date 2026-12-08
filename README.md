# LSB Image Steganography

A command-line C program to hide and extract secret text files inside 24-bit `.bmp` images using Least Significant Bit (LSB) steganography.

## What It Does
- **Encode (`-e`)**: Embeds a magic string (`#*`), secret file extension, secret file size, and secret message into the LSB of BMP pixel bytes.
- **Decode (`-d`)**: Verifies the magic string from a stego BMP image and extracts the hidden text back to an output file.
- **Capacity Check**: Verifies that the source BMP image has enough pixel bytes before encoding.

## Files
- `main.c` – Parses command-line arguments and runs encoding or decoding mode.
- `encode.c` / `encode.h` – Copies the 54-byte BMP header, checks capacity, and encodes data into LSBs.
- `decode.c` / `decode.h` – Validates the magic string and extracts the hidden file from LSBs.
- `types.h` – `Status` and `OperationType` enums.
- `beautiful.bmp` / `secret.txt` – Sample 24-bit BMP image and text file for testing.

## Build and Run

Compile with `gcc`:
```bash
gcc main.c encode.c decode.c -o steganography
```

Encode a secret file into a BMP image:
```bash
./steganography -e beautiful.bmp secret.txt stego.bmp
```

Decode the secret file from the stego image:
```bash
./steganography -d stego.bmp output.txt
```

## Implementation Notes
- Copies the first 54 bytes (BMP header) unchanged so the image remains a valid 24-bit BMP.
- Uses bitwise operations (`&`, `|`, `>>`, `<<`) to replace only the least significant bit of each pixel byte, keeping visual changes imperceptible.

## Screenshots

### Encode
<img width="1920" height="532" alt="encode png" src="https://github.com/user-attachments/assets/d75abf43-f609-49fa-980f-4641e2405358" />



### Decode
<img width="1920" height="500" alt="decode png" src="https://github.com/user-attachments/assets/c98f0bdd-65d6-438b-8847-b8d1dbbe23bd" />



## Author
Gowtham S — [GitHub](https://github.com/gowtham-embedded) | [LinkedIn](https://www.linkedin.com/in/gowtham-s-01b81a289/)
