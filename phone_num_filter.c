// Gavin Waako
// Phone number filter course project

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

FILE *outFile;
pthread_mutex_t lock;

// check if the number is valid
int isValid(char phone[])
{
    int len = strlen(phone);
    int i;

    // For XXX-XXX-XXXX format, check if the length is 12 and the dashes are in the correct positions
    if (len == 12) {
        for (i = 0; i < 12; i++) {
            if (i == 3 || i == 7) {
                if (phone[i] != '-')
                    return 0;
            }
            else {
                if (!isdigit(phone[i]))
                    return 0;
            }
        }
        return 1;
    }

    // For XXXXXXXXX format, check if the length is 9 and all characters are digits
    if (len == 9) {
        for (i = 0; i < 9; i++) {
            if (!isdigit(phone[i]))
                return 0;
        }
        return 1;
    }

    return 0;
}

// Each thread runs this function with one file name
void *readFile(void *arg)
{
    char *fileName = (char *)arg;
    char line[100];

    FILE *inFile = fopen(fileName, "r");
    if (inFile == NULL) {
        printf("Could not open %s\n", fileName);
        return NULL;
    }

    while (fgets(line, 100, inFile) != NULL) {
        // remove the newline at the end
        line[strcspn(line, "\r\n")] = '\0';

        if (isValid(line)) {
            pthread_mutex_lock(&lock);
            fprintf(outFile, "%s\n", line);
            pthread_mutex_unlock(&lock);
        }
    }

    fclose(inFile);
    return NULL;
}

int main()
{
    pthread_t thread1, thread2;

    outFile = fopen("valid_phones.txt", "w");
    if (outFile == NULL) {
        printf("Could not create valid_phones.txt\n");
        return 1;
    }

    pthread_mutex_init(&lock, NULL);

    pthread_create(&thread1, NULL, readFile, "phone1.txt");
    pthread_create(&thread2, NULL, readFile, "phone2.txt");

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    pthread_mutex_destroy(&lock);
    fclose(outFile);

    printf("Done! Valid numbers are in valid_phones.txt\n");
    return 0;
}