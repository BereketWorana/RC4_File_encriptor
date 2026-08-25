#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// this is the secret password used to scramble the file
// the decrypt program must use the SAME password
char key[] = "mypassword1";

int main() {
    // open the file, "rb" means read binary (not just text)
    FILE *f = fopen("file.txt", "rb");
    if (f == NULL) {
        printf("could not open file.txt\n");
        return 1;
    }

    // find out how big the file is
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET); // go back to the start

    // make a box in memory big enough to hold the whole file
    unsigned char data[size];

    // read the file into that box
    fread(data, 1, size, f);
    fclose(f);

    // ---- RC4 part 1: shuffle a box of 256 numbers using the key ----
    int box[256];
    for (int i = 0; i < 256; i++) {
        box[i] = i; // fill box with 0,1,2,3....255
    }

    int keylen = strlen(key);
    int j = 0;
    for (int i = 0; i < 256; i++) {
        j = (j + box[i] + key[i % keylen]) % 256;

        // swap box[i] and box[j]
        int temp = box[i];
        box[i] = box[j];
        box[j] = temp;
    }

    // ---- RC4 part 2: use the shuffled box to scramble the file data ----
    int i = 0;
    j = 0;
    for (int n = 0; n < size; n++) {
        i = (i + 1) % 256;
        j = (j + box[i]) % 256;

        // swap again
        int temp = box[i];
        box[i] = box[j];
        box[j] = temp;

        int rand_byte = box[(box[i] + box[j]) % 256];

        // XOR mixes the file byte with our random byte
        // doing this twice with the same key undoes it
        data[n] = data[n] ^ rand_byte;
    }

    // save the scrambled data back into file.txt
    f = fopen("file.txt", "wb");
    fwrite(data, 1, size, f);
    fclose(f);

    printf("done! file.txt is now encrypted (%d bytes)\n", size);
    return 0;
}
