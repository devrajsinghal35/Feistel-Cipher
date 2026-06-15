# Multi-Round Feistel Cipher Simulator

A modular cryptographic simulation written in **C** alongside an interactive **JavaScript** single-page web environment. This project showcases the fundamental mathematical mechanics behind symmetric key block ciphers—specifically mapping out data splitting, substitution/diffusion round networks, and reversible key routing.

## 🚀 Live Interactive Demo
Try out the web version instantly on your browser: 
**[👉 Replace with your live GitHub Pages Link Here]**

---

## 🛠️ Cryptographic Architecture

A Feistel network relies on splitting a discrete data block into two equal halves ($L$ and $R$) and applying an asymmetric round function to only one half per iteration. This design guarantees mathematical reversibility without requiring an invertible round function ($F$).

### Encryption Round Design
* $L_{i} = R_{i-1}$
* $R_{i} = L_{i-1} \oplus F(R_{i-1}, K_{i})$

### Decryption Round Design
Decryption applies the identical algorithmic layout but processes the subkey array sequence in reverse order ($K_n$ down to $K_1$).

---

## 💻 Local Compilation & Execution (C Engine)

To compile and run the native machine simulation locally via standard terminals:

```bash
# 1. Move into the source folder
cd src

# 2. Compile with GCC
gcc feistel.c -o feistel

# 3. Run the compiled executable
./feistel