#include <stdio.h>
#include <stdlib.h>

#define ROUNDS 4

// Core F-Box round function
unsigned char round_function(unsigned char val, unsigned char key) {
    return (val ^ key) + 2; 
}

// Cyclic shift key generation schedule
void generate_round_keys(unsigned char master_key, unsigned char keys[]) {
    for (int i = 0; i < ROUNDS; i++) {
        keys[i] = (master_key >> i) | (master_key << (8 - i)); 
    }
}

// Core Feistel Engine
unsigned int feistel_cipher(unsigned int block, unsigned char keys[], int is_decrypt) {
    unsigned char left = (block >> 8) & 0xFF;
    unsigned char right = block & 0xFF;
    unsigned char temp;

    printf("\n--- Starting %s ---\n", is_decrypt ? "Decryption" : "Encryption");
    printf("Initial Halves -> Left: 0x%02X, Right: 0x%02X\n", left, right);

    for (int i = 0; i < ROUNDS; i++) {
        int key_index = is_decrypt ? (ROUNDS - 1 - i) : i;
        
        temp = left;
        left = right;
        right = temp ^ round_function(right, keys[key_index]);

        printf("Round %d [Key: 0x%02X] -> Left: 0x%02X, Right: 0x%02X\n", i + 1, keys[key_index], left, right);
    }

    return (right << 8) | left;
}

int main() {
    unsigned int original_data;
    unsigned int master_key_input;
    unsigned char round_keys[ROUNDS];

    printf("=========================================\n");
    printf("   Interactive Feistel Cipher Simulator  \n");
    printf("=========================================\n");

    printf("Enter a 16-bit integer to encrypt (0 - 65535): ");
    if (scanf("%u", &original_data) != 1 || original_data > 65535) {
        printf("Invalid input.\n");
        return 1;
    }

    printf("Enter an 8-bit Master Key (0 - 255): ");
    if (scanf("%u", &master_key_input) != 1 || master_key_input > 255) {
        printf("Invalid key.\n");
        return 1;
    }

    unsigned char master_key = (unsigned char)master_key_input;
    generate_round_keys(master_key, round_keys);

    unsigned int ciphertext = feistel_cipher(original_data, round_keys, 0);
    printf("\n>>> Final Ciphertext: %u (Hex: 0x%04X) <<<\n", ciphertext, ciphertext);

    unsigned int decrypted_data = feistel_cipher(ciphertext, round_keys, 1);
    printf("\n>>> Final Decrypted Data: %u (Hex: 0x%04X) <<<\n", decrypted_data, decrypted_data);

    printf("\n=========================================\n");
    if (original_data == decrypted_data) {
        printf("SUCCESS: Decrypted data matches the original!\n");
    } else {
        printf("FAILURE: Decryption failed.\n");
    }
    printf("=========================================\n");

    return 0;
}