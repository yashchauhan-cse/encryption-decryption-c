#include <stdio.h>
#include <string.h>

int searchD(char ch);
int searchE(char ch);
int indSearch(char ch);
int normaliseAndValidateKey(char ch[]);
void saveKeys();
void loadKeys();

char encAS[27] = "";
char encAC[27] = "";
char encD[11] = "";
char decD[11] = "0123456789";
char decAC[27] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
char decAS[27] = "abcdefghijklmnopqrstuvwxyz";

int main() {
    char mes[5001];
    loadKeys();
    while(1) {
        printf("\n\t======= MENU =======");
        printf("\n\t1] Insert new key");
        printf("\n\t2] Encrypt message");
        printf("\n\t3] Decrypt message");
        printf("\n\t4] Exit");

        int choice = 0;
        printf("\n\n\tEnter choice : ");
        scanf("%d", &choice);
        if(choice == 1) {
            char tempKeyA[27], tempKeyD[11];
            printf("\n\t-------- Rules of making key --------");
            printf("\n\t1. No space is allowed");
            printf("\n\t2. No duplicates are allowed");
            printf("\n\t3. Alphabet key is consist of 26 characters");
            printf("\n\t4. Numerical key is consist of 10 digits");
            printf("\n\t5. You can enter Alphabet key in any case");
            printf("\n\n\tEnter Key for Alphabets : ");
            scanf(" %26s", tempKeyA);
            if(normaliseAndValidateKey(tempKeyA) == 1) {
                for(int i = 0; i < 26; i++)
                    if(tempKeyA[i] >= 65 && tempKeyA[i] <= 90)
                        tempKeyA[i] += 32;
                for(int i = 0; i < 26; i++)
                    encAS[i] = tempKeyA[i];

                for(int i = 0; i < 26; i++)
                    if(tempKeyA[i] >= 97 && tempKeyA[i] <= 122)
                        tempKeyA[i] -= 32;
                for(int i = 0; i < 26; i++)
                    encAC[i] = tempKeyA[i];
                printf("\tAlphabet Key added successfully\n\n");
            }
            else {
                printf("\tInvalid Alphabet Key\n");
                return 0;
            }
            
            printf("\tEnter Key for Numbers : ");
            scanf(" %10s", tempKeyD);
            if(normaliseAndValidateKey(tempKeyD) == 1) {
                for(int i = 0; i < 10; i++)
                    encD[i] = tempKeyD[i];
                printf("\tNumerical Key added successfully\n\n");
                saveKeys();
            }
            else {
                printf("\tInvalid Numerical Key\n");
                return 0;
            }
        }
        else if(choice == 2) {
            if(strlen(encAC) == 0) {
                printf("\n\tNo Key found.\n\tUpdate key to encrypt text\n\n");
                continue;
            }
            printf("\n\tEnter text to encrypt (Max 5000 characters) : ");
            scanf(" %[^\n]s", mes);
            int len = strlen(mes);
            for(int i = 0; i < len; i++) {
                if(searchE(mes[i]) == 1) {
                    if(mes[i] >= 65 && mes[i] <= 90)
                        mes[i] = encAC[mes[i] - 65];
                    else if(mes[i] >= 97 && mes[i] <= 122)
                        mes[i] = encAS[mes[i] - 97];
                    else if(mes[i] >= 48 && mes[i] <= 57)
                        mes[i] = encD[mes[i] - 48];
                }
            }
            printf("\n\tEncrypted message : %s\n\n", mes);
        }
        else if(choice == 3) {
            if(strlen(encAC) == 0) {
                printf("\n\tNo Key found\n\tUpdate key to decrypt text\n\n");
                continue;
            }
            printf("\n\tEnter text to decrypt (Max 5000 characters) : ");
            scanf(" %[^\n]s", mes);
            int len = strlen(mes);
            for(int i = 0; i < len; i++) {
                if(searchD(mes[i]) == 1) {
                    if(mes[i] >= 65 && mes[i] <= 90)
                        mes[i] = decAC[indSearch(mes[i])];
                    else if(mes[i] >= 97 && mes[i] <= 122)
                        mes[i] = decAS[indSearch(mes[i])];
                    else if(mes[i] >= 48 && mes[i] <= 57)
                        mes[i] = decD[indSearch(mes[i])];
                }
            }
            printf("\n\tDecrypted message : %s\n\n", mes);
        }
        else if(choice == 4)
            return 0;
        else
            printf("\n\tInvalid choice");
    }
    return 0;
}

int searchE(char ch) {
    for(int i = 0; i < 26; i++)
        if(ch == encAC[i] || ch == encAS[i])
            return 1;
    for(int i = 0; i < 10; i++)
        if(ch == encD[i])
            return 1;
    return 0;
}

int searchD(char ch) {
    for(int i = 0; i < 26; i++)
        if(ch == decAC[i] || ch == decAS[i])
            return 1;
    for(int i = 0; i < 10; i++)
        if(ch == decD[i])
            return 1;
    return 0;
}

int indSearch(char ch) {
    for(int i = 0; i < 26; i++)
        if(ch == encAC[i] || ch == encAS[i])
            return i;
    for(int i = 0; i < 10; i++)
        if(ch == encD[i])
            return i;
}

int normaliseAndValidateKey(char key[]) {
    if(strlen(key) == 26) {
        for(int i = 0; i < strlen(key); i++) {
            if(key[i] >= 65 && key[i] <= 90)
                key[i] += 32;
            if(key[i] > 122 || key[i] < 97)
                return 0;
        }

        char temp[27] = "";
        for(int i = 0; i < 26; i++)
            temp[key[i] - 97] = key[i];
        temp[26] = '\0';
        if(strcmp(temp, decAS) == 0)
            return 1;
    }
    if(strlen(key) == 10) {
        char temp[11] = "";
        for(int i = 0; i < 10; i++)
            if(key[i] > 57 || key[i] < 48)
                return 0;
        for(int i = 0; i < 10; i++)
            temp[key[i] - 48] = key[i];
        temp[10] = '\0';
        if(strcmp(temp, decD) == 0)
            return 1;

    }
    return 0;
}

void saveKeys() {
    FILE *fp = fopen("keys.txt", "w");
    if(fp == NULL) {
        printf("\n\tError saving keys to file\n");
        return;
    }
    fprintf(fp, "%s\n", encAC);
    fprintf(fp, "%s\n", encAS);
    fprintf(fp, "%s\n", encD);
    fclose(fp);
}

void loadKeys() {
    FILE *fp = fopen("keys.txt", "r");
    if(fp == NULL)
        return;
    fscanf(fp, "%26s", encAC);
    fscanf(fp, "%26s", encAS);
    fscanf(fp, "%10s", encD);
    fclose(fp);
}
