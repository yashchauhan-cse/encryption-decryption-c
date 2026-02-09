#include <stdio.h>
#include <string.h>
#include <ctype.h>

int searchAlphabet(char ch);
int indSearch(char ch);
int validateKey(const char key[]);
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
        if(scanf("%d", &choice) != 1) break;

        if(choice == 1) {
            char tempKeyA[100], tempKeyD[100];
            
            printf("\n\tEnter Key for Alphabets (26 chars): ");
            scanf(" %99s", tempKeyA);
            
            if(validateKey(tempKeyA) && strlen(tempKeyA) == 26) {
                for(int i = 0; i < 26; i++) {
                    encAS[i] = tolower(tempKeyA[i]);
                    encAC[i] = toupper(tempKeyA[i]);
                }
                encAS[26] = '\0';
                encAC[26] = '\0';
                printf("\tAlphabet Key added successfully\n");
            } else {
                printf("\tInvalid Alphabet Key! Must be 26 unique letters.\n");
                continue; 
            }
            
            printf("\tEnter Key for Numbers (10 digits): ");
            scanf(" %99s", tempKeyD);
            if(validateKey(tempKeyD) && strlen(tempKeyD) == 10) {
                strncpy(encD, tempKeyD, 10);
                encD[10] = '\0';
                printf("\tNumerical Key added successfully\n");
                saveKeys();
            } else {
                printf("\tInvalid Numerical Key! Must be 10 unique digits.\n");
            }
        }
        else if(choice == 2) {
            if(strlen(encAC) == 0) {
                printf("\n\tNo Key found. Update key first.\n");
                continue;
            }
            printf("\n\tEnter text to encrypt: ");
            scanf(" %[^\n]s", mes);
            for(int i = 0; mes[i] != '\0'; i++) {
                if(isupper(mes[i]))      mes[i] = encAC[mes[i] - 'A'];
                else if(islower(mes[i])) mes[i] = encAS[mes[i] - 'a'];
                else if(isdigit(mes[i])) mes[i] = encD[mes[i] - '0'];
            }
            printf("\n\tEncrypted message : %s\n", mes);
        }
        else if(choice == 3) {
            if(strlen(encAC) == 0) {
                printf("\n\tNo Key found.\n");
                continue;
            }
            printf("\n\tEnter text to decrypt: ");
            scanf(" %[^\n]s", mes);
            for(int i = 0; mes[i] != '\0'; i++) {
                int idx = indSearch(mes[i]);
                if(idx != -1) {
                    if(isupper(mes[i]))      mes[i] = decAC[idx];
                    else if(islower(mes[i])) mes[i] = decAS[idx];
                    else if(isdigit(mes[i])) mes[i] = decD[idx];
                }
            }
            printf("\n\tDecrypted message : %s\n", mes);
        }
        else if(choice == 4) return 0;
    }
    return 0;
}

int indSearch(char ch) {
    if(isupper(ch)) {
        for(int i = 0; i < 26; i++) if(ch == encAC[i]) return i;
    } else if(islower(ch)) {
        for(int i = 0; i < 26; i++) if(ch == encAS[i]) return i;
    } else if(isdigit(ch)) {
        for(int i = 0; i < 10; i++) if(ch == encD[i]) return i;
    }
    return -1;
}

int validateKey(const char key[]) {
    int len = strlen(key);
    for(int i = 0; i < len; i++) {
        for(int j = i + 1; j < len; j++) {
            if(tolower(key[i]) == tolower(key[j])) return 0; // Duplicate found
        }
        if(len == 26 && !isalpha(key[i])) return 0;
        if(len == 10 && !isdigit(key[i])) return 0;
    }
    return 1;
}

void saveKeys() {
    FILE *fp = fopen("keys.txt", "w");
    if(!fp) return;
    fprintf(fp, "%s\n%s\n%s", encAC, encAS, encD);
    fclose(fp);
}

void loadKeys() {
    FILE *fp = fopen("keys.txt", "r");
    if(!fp) return;
    fscanf(fp, "%26s %26s %10s", encAC, encAS, encD);
    fclose(fp);
}
