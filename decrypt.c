#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// SAME password as encrypt.c, or this will not work!
char key[] = "mypassword1";

int main() {
    // open the (now scrambled) file.txt
    FILE *f = fopen("file.txt", "rb");
    if (f == NULL) {
        printf("could not open file.txt\n");
        return 1;
    }

    // find out how big the file is
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET);

    // make a box in memory big enough to hold the whole file
    unsigned char data[size];

    fread(data, 1, size, f);
    fclose(f);

    // ---- RC4 part 1: shuffle a box of 256 numbers using the key ----
    // (this is the exact same code as encrypt.c, RC4 needs to
    //  rebuild the SAME shuffle to undo the scrambling)
    int box[256];
    for (int i = 0; i < 256; i++) {
        box[i] = i;
    }

    int keylen = strlen(key);
    int j = 0;
    for (int i = 0; i < 256; i++) {
        j = (j + box[i] + key[i % keylen]) % 256;

        int temp = box[i];
        box[i] = box[j];
        box[j] = temp;
    }

    // ---- RC4 part 2: undo the scrambling ----
    // this looks identical to encrypt.c because XOR-ing twice
    // with the same key brings back the original file
    int i = 0;
    j = 0;
    for (int n = 0; n < size; n++) {
        i = (i + 1) % 256;
        j = (j + box[i]) % 256;

        int temp = box[i];
        box[i] = box[j];
        box[j] = temp;

        int rand_byte = box[(box[i] + box[j]) % 256];
        data[n] = data[n] ^ rand_byte;
    }

    // save the restored (original) data back into file.txt
    f = fopen("file.txt", "wb");
    fwrite(data, 1, size, f);
    fclose(f);

    printf("done! file.txt is decrypted back to normal (%d bytes)\n", size);
    return 0;
}
