#include <iostream>

using namespace std;

//1: Aligning the rows of two files
void compareFiles() {
    cout << "\n\n";

    char filename1[100], filename2[100];
    cout << "Введіть ім'я першого файлу: ";
    cin >> filename1;
    cout << "Введіть ім'я другого файлу: ";
    cin >> filename2;

    //Opening files for reading
    FILE* file1 = fopen(filename1, "r");
    FILE* file2 = fopen(filename2, "r");

    if (!file1) {
        cout << "Помилка: не вдалося відкрити файл " << filename1 << endl;
        return;
    }

    if (!file2) {
        cout << "Помилка: не вдалося відкрити файл " << filename2 << endl;
        fclose(file1);
        return;
    }

    char line1[1000], line2[1000];
    int lineNumber = 1;
    bool filesAreIdentical = true;

    //read the files deleted
    while (fgets(line1, 1000, file1) || fgets(line2, 1000, file2)) {
        //symbols of the new row for leveling are visible
        for (int i = 0; line1[i] != '\0'; i++) {
            if (line1[i] == '\n') line1[i] = '\0';
        }
        for (int i = 0; line2[i] != '\0'; i++) {
            if (line2[i] == '\n') line2[i] = '\0';
        }

        //Leveling the rows
        bool different = false;
        for (int i = 0; line1[i] != '\0' || line2[i] != '\0'; i++) {
            if (line1[i] != line2[i]) {
                different = true;
                break;
            }
        }

        if (different) {
            filesAreIdentical = false;
            cout << "Рядок " << lineNumber << " не збігається:\n";
            cout << "Файл 1: " << (line1[0] == '\0' ? "(порожній або кінець)" : line1) << endl;
            cout << "Файл 2: " << (line2[0] == '\0' ? "(порожній або кінець)" : line2) << endl;
            cout << "---\n";
        }
        lineNumber++;

        //Clearing buffers for the next iteration
        line1[0] = '\0';
        line2[0] = '\0';
    }

    if (filesAreIdentical) {
        cout << "Файли повністю збігаються!\n";
    }

    fclose(file1);
    fclose(file2);
}

//Function for checking chi symbol - voice
bool isVowel(char c) {
    char vowels[] = "aeiouyаеєиіїоуюяAEIOUYАЕЄИІЇОУЮЯ";
    for (int i = 0; vowels[i] != '\0'; i++) {
        if (c == vowels[i]) return true;
    }
    return false;
}

//function for checking the symbol is correct
bool isConsonant(char c) {
    char consonants[] = "bcdfghjklmnpqrstvwxzбвгґджзйклмнпрстфхцчшщBCDFGHJKLMNPQRSTVWXZБВГҐДЖЗЙКЛМНПРСТФХЦЧШЩ";
    for (int i = 0; consonants[i] != '\0'; i++) {
        if (c == consonants[i]) return true;
    }
    return false;
}

//Function for converting symbol - digit
bool isDigit(char c) {
    return (c >= '0' && c <= '9');
}

//Function for converting chi symbol - letter
bool isLetter(char c) {
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= 'а' && c <= 'я') || (c >= 'А' && c <= 'Я') ||
        c == 'є' || c == 'Є' || c == 'і' || c == 'І' ||
        c == 'ї' || c == 'Ї' || c == 'ґ' || c == 'Ґ');
}

//2: Statistics file
void fileStatistics() {

    char inputFilename[100], outputFilename[100];
    cout << "Введіть ім'я вхідного файлу: ";
    cin >> inputFilename;
    cout << "Введіть ім'я вихідного файлу для статистики: ";
    cin >> outputFilename;

    FILE* inputFile = fopen(inputFilename, "r");
    if (!inputFile) {
        cout << "Помилка: не вдалося відкрити файл " << inputFilename << endl;
        return;
    }

    FILE* outputFile = fopen(outputFilename, "w");
    if (!outputFile) {
        cout << "Помилка: не вдалося створити файл " << outputFilename << endl;
        fclose(inputFile);
        return;
    }

    int charCount = 0;
    int lineCount = 0;
    int vowelCount = 0;
    int consonantCount = 0;
    int digitCount = 0;

    char ch;
    bool newLine = true;

    //Read the file character by character
    while ((ch = fgetc(inputFile)) != EOF) {
        charCount++;

        if (newLine) {
            lineCount++;
            newLine = false;
        }

        if (ch == '\n') {
            newLine = true;
        }

        if (isVowel(ch)) {
            vowelCount++;
        }
        else if (isConsonant(ch)) {
            consonantCount++;
        }
        else if (isDigit(ch)) {
            digitCount++;
        }
    }

    //record statistics in the output file
    fprintf(outputFile, "Статистика файлу: %s\n", inputFilename);
    fprintf(outputFile, "================================\n");
    fprintf(outputFile, "Кількість символів: %d\n", charCount);
    fprintf(outputFile, "Кількість рядків: %d\n", lineCount);
    fprintf(outputFile, "Кількість голосних букв: %d\n", vowelCount);
    fprintf(outputFile, "Кількість приголосних букв: %d\n", consonantCount);
    fprintf(outputFile, "Кількість цифр: %d\n", digitCount);

    //Statistics are also displayed on the screen
    cout << "\nСтатистика записана у файл " << outputFilename << ":\n";
    cout << "Кількість символів: " << charCount << "\n";
    cout << "Кількість рядків: " << lineCount << "\n";
    cout << "Кількість голосних букв: " << vowelCount << "\n";
    cout << "Кількість приголосних букв: " << consonantCount << "\n";
    cout << "Кількість цифр: " << digitCount << "\n";

    fclose(inputFile);
    fclose(outputFile);
}

//Function for encrypting a symbol with a Caesar cipher
char encryptChar(char c, int key) {
    if (!isLetter(c)) {
        return c; //Non-letters are not encrypted
    }

    //Ukrainian small letters
    char ukrLower[] = "абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";
    // Ukrainian Great Literary
    char ukrUpper[] = "АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    //English small letters
    char engLower[] = "abcdefghijklmnopqrstuvwxyz";
    //English great letters
    char engUpper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    //check which alphabet the symbol appears in
    for (int i = 0; ukrLower[i] != '\0'; i++) {
        if (c == ukrLower[i]) {
            return ukrLower[(i + key) % 33]; //33 - anniversary of the Ukrainian alphabet
        }
    }

    for (int i = 0; ukrUpper[i] != '\0'; i++) {
        if (c == ukrUpper[i]) {
            return ukrUpper[(i + key) % 33];
        }
    }

    for (int i = 0; engLower[i] != '\0'; i++) {
        if (c == engLower[i]) {
            return engLower[(i + key) % 26]; //26 - anniversary of the English alphabet
        }
    }

    for (int i = 0; engUpper[i] != '\0'; i++) {
        if (c == engUpper[i]) {
            return engUpper[(i + key) % 26];
        }
    }

    return c;
}

//Function for decrypting a symbol using the Caesar cipher
char decryptChar(char c, int key) {
    if (!isLetter(c)) {
        return c; //Non-letters cannot be deciphered
    }

    char ukrLower[] = "абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";
    char ukrUpper[] = "АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    char engLower[] = "abcdefghijklmnopqrstuvwxyz";
    char engUpper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int i = 0; ukrLower[i] != '\0'; i++) {
        if (c == ukrLower[i]) {
            return ukrLower[(i - key + 33) % 33];
        }
    }

    for (int i = 0; ukrUpper[i] != '\0'; i++) {
        if (c == ukrUpper[i]) {
            return ukrUpper[(i - key + 33) % 33];
        }
    }

    for (int i = 0; engLower[i] != '\0'; i++) {
        if (c == engLower[i]) {
            return engLower[(i - key + 26) % 26];
        }
    }

    for (int i = 0; engUpper[i] != '\0'; i++) {
        if (c == engUpper[i]) {
            return engUpper[(i - key + 26) % 26];
        }
    }

    return c;
}

//3: Caesar Cipher
void caesarCipher() {

    char inputFilename[100], outputFilename[100];
    int key;

    cout << "Введіть ім'я вхідного файлу: ";
    cin >> inputFilename;
    cout << "Введіть ім'я вихідного файлу: ";
    cin >> outputFilename;
    cout << "Введіть ключ шифрування (ціле число): ";
    cin >> key;

    FILE* inputFile = fopen(inputFilename, "r");
    if (!inputFile) {
        cout << "Помилка: не вдалося відкрити файл " << inputFilename << endl;
        return;
    }

    FILE* outputFile = fopen(outputFilename, "w");
    if (!outputFile) {
        cout << "Помилка: не вдалося створити файл " << outputFilename << endl;
        fclose(inputFile);
        return;
    }

    char ch;

    //Readable encrypted and written character by character
    while ((ch = fgetc(inputFile)) != EOF) {
        char encryptedChar = encryptChar(ch, key);
        fputc(encryptedChar, outputFile);
    }

    cout << "Файл успішно зашифровано! Результат записано у " << outputFilename << endl;

    fclose(inputFile);
    fclose(outputFile);
}

//Additional function for decryption
void caesarDecipher() {

    char inputFilename[100], outputFilename[100];
    int key;

    cout << "Введіть ім'я зашифрованого файлу: ";
    cin >> inputFilename;
    cout << "Введіть ім'я вихідного файлу: ";
    cin >> outputFilename;
    cout << "Введіть ключ розшифрування (ціле число): ";
    cin >> key;

    FILE* inputFile = fopen(inputFilename, "r");
    if (!inputFile) {
        cout << "Помилка: не вдалося відкрити файл " << inputFilename << endl;
        return;
    }

    FILE* outputFile = fopen(outputFilename, "w");
    if (!outputFile) {
        cout << "Помилка: не вдалося створити файл " << outputFilename << endl;
        fclose(inputFile);
        return;
    }

    char ch;

    while ((ch = fgetc(inputFile)) != EOF) {
        char decryptedChar = decryptChar(ch, key);
        fputc(decryptedChar, outputFile);
    }

    cout << "Файл успішно розшифровано! Результат записано у " << outputFilename << endl;

    fclose(inputFile);
    fclose(outputFile);
}

//Demonstration of robotic encryption
void demonstrateCaesar() {
    cout << "\n--- Демонстрація шифру Цезаря ---\n";

    //Creating a test file
    FILE* testFile = fopen("test_input.txt", "w");
    if (testFile) {
        fprintf(testFile, "Кохайтесь, чорнобриві, та не з москалями!\n");
        fprintf(testFile, "Hello World! 123\n");
        fprintf(testFile, "Україна - це сила!\n");
        fclose(testFile);
    }

    cout << "Оригінальний текст з файлу test_input.txt:\n";

    //Original text displayed
    FILE* inputFile = fopen("test_input.txt", "r");
    if (inputFile) {
        char line[1000];
        while (fgets(line, 1000, inputFile)) {
            cout << line;
        }
        fclose(inputFile);
    }

    //shifor
    inputFile = fopen("test_input.txt", "r");
    FILE* encryptedFile = fopen("encrypted.txt", "w");

    int key = 3;

    if (inputFile && encryptedFile) {
        char ch;
        cout << "\nЗашифрований текст (ключ = " << key << "):\n";
        while ((ch = fgetc(inputFile)) != EOF) {
            char encryptedChar = encryptChar(ch, key);
            fputc(encryptedChar, encryptedFile);
            cout << encryptedChar;
        }
        cout << endl;
    }

    if (inputFile) fclose(inputFile);
    if (encryptedFile) fclose(encryptedFile);
}

int main() {
    int choice;

    do {
        cout << "1. Порівняння двох файлів\n";
        cout << "2. Статистика файлу\n";
        cout << "3. Шифрування шифром Цезаря\n";
        cout << "4. Розшифрування шифром Цезаря\n";
        cout << "5. Демонстрація шифру Цезаря\n";
        cout << "0. Вихід\n";
        cout << "Виберіть завдання: ";
        cin >> choice;

        switch (choice) {
        case 1:
            compareFiles();
            break;
        case 2:
            fileStatistics();
            break;
        case 3:
            caesarCipher();
            break;
        case 4:
            caesarDecipher();
            break;
        case 5:
            demonstrateCaesar();
            break;
        case 0:
            cout << "До побачення!\n";
            break;
        default:
            cout << "Невірний вибір! Спробуйте ще раз.\n";
        }
    } while (choice != 0);
}