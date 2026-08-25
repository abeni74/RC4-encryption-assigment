#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void run_rc4(unsigned char *data, int size, unsigned char *key, int keySize)
{
    unsigned char S[256];
    int i, j = 0;
    unsigned char swap;

    for (i = 0; i < 256; i++)
    {
        S[i] = i;
    }

    for (i = 0; i < 256; i++)
    {
        j = (j + S[i] + key[i % keySize]) % 256;

        swap = S[i];
        S[i] = S[j];
        S[j] = swap;
    }

    
    int x = 0;
    int y = 0;

    for (int k = 0; k < size; k++)
    {
        x = (x + 1) % 256;
        y = (y + S[x]) % 256;

        swap = S[x];
        S[x] = S[y];
        S[y] = swap;

        unsigned char keyByte = S[(S[x] + S[y]) % 256];
        data[k] ^= keyByte;
    }
}

int main()
{
    const char *fileName = "insa.txt";
    unsigned char key[] = "mysecretkey";

    FILE *file = fopen(fileName, "rb+");

    if (file == NULL)
    {
        printf("Cannot open file.\n");
        return 1;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    rewind(file);

    // Create memory for the file
    unsigned char *data = malloc(fileSize);

    if (data == NULL)
    {
        printf("Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    // Read, decrypt and save
    fread(data, 1, fileSize, file);

    run_rc4(data, (int)fileSize, key, strlen((char *)key));

    rewind(file);
    fwrite(data, 1, fileSize, file);

    fclose(file);
    free(data);

    printf("File decrypted successfully.\n");

    return 0;
}