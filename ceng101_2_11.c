#include <stdio.h>
#include <math.h>

void specialityChecker(long long studentNo);
void departmentFinder(long long studentNo);
int certificateSpecifier(void);
int vowelCounter(void);

int main(void) {
  long long studentNumber, tempNumber;
  long long firstDigitFromTheLeft, departmentNumber, lastTwoDigits;
  int digitCount, sumOfSevenDigits;
  do {

    puts("Please enter a valid student number.(-1 to exit)");
    int inputChar;
    int isNegative = 0;
    int isInvalid = 0;
    int charCount = 0;
    studentNumber = 0;

    while ((inputChar = getchar()) != '\n' && inputChar != EOF) {
      if (charCount == 0 && inputChar == '-') {
        isNegative = 1;
      } else if (inputChar >= '0' && inputChar <= '9') {
        studentNumber = studentNumber * 10 + (inputChar - '0');
      } else {
        isInvalid = 1;
      }
      charCount++;
    }

    if (inputChar == EOF && charCount == 0)
      return 0;

    if (isInvalid || charCount == 0 || (isNegative && charCount == 1)) {
      puts("Invalid input.");
      continue;
    }

    if (isNegative)
      studentNumber = -studentNumber;
    if (studentNumber == -1)
      return 0;
    if (studentNumber < 0) {
      puts("Invalid student number.");
      continue;
    }

    // DIGIT CHECK
    digitCount = 0;
    firstDigitFromTheLeft = 0;
    tempNumber = studentNumber;
    while (tempNumber != 0) {
      firstDigitFromTheLeft = tempNumber % 10;
      tempNumber /= 10;
      digitCount++;
    }

    if (digitCount != 9) {
      puts("incorrect digit count");
      puts("Invalid student number.");
      continue;
    }

    // leftmost digit even/odd check
    if (firstDigitFromTheLeft % 2 == 1) {
      puts("Invalid student number.");
      continue;
    }
    // leftmost third number check
    //
    if ((studentNumber / 1000000 % 10) != 0) {
      puts("Invalid student number.");
      puts("third number issue");
      continue;
    }

    // department number check
    //
    tempNumber = studentNumber;
    tempNumber /= 1000; // remove the last three digits
    tempNumber %= 1000; // get the last three digits
    departmentNumber = tempNumber;

    if (!((departmentNumber > 400) && (departmentNumber < 410))) {
      puts("INCORRECT DEPARTMENT");
      continue;
    }

    // sum of the seven digits check
    sumOfSevenDigits = 0;
    tempNumber = studentNumber / 100;
    int lastDigit;
    for (int i = 1; i <= 7; i++) {
      lastDigit = tempNumber % 10;
      tempNumber /= 10;

      sumOfSevenDigits += lastDigit;
    }
    //printf("Sum of the seven digits %d\n", sumOfSevenDigits);

    // last two digits check
    lastTwoDigits = studentNumber % 100;
    //printf("last two digits %lld\n", lastTwoDigits);

    if (lastTwoDigits != sumOfSevenDigits) {
      //puts("EQUALITYCHECK FAILED");

      continue;
    }

    else {

      //puts("EQUALITYCHECK PASSED");

      // BURADAN DEVAM EDILECEK
      specialityChecker(studentNumber);
      departmentFinder(studentNumber);
    }

  } while (1);
}
void specialityChecker(long long studentNo){
    long long firstDigit, lastTwoDigits;
    int onesDigitOfTheProduct;
    firstDigit = studentNo / 100000000;
    lastTwoDigits = studentNo % 100;
    onesDigitOfTheProduct = (firstDigit + lastTwoDigits)*(abs(firstDigit - lastTwoDigits)) % 10;
    if (onesDigitOfTheProduct == 0){
        printf("The entered student number is special!\n");
    }
    else {
        printf("The entered student number is not special!\n");
        vowelCounter();
    }
}
int vowelCounter(void){
    int studentName;
    int aCount = 0;
    int eCount = 0;
    int iCount = 0;
    int oCount = 0;
    int uCount = 0;
    printf("Enter Full Name (with English letters only):\n");

    while ((studentName = getchar()) != '\n' && studentName != EOF) {
        if (studentName == 'a' || studentName == 'A'){
            aCount++;
        }
        else if (studentName == 'e' || studentName == 'E'){
            eCount++;
        }
        else if (studentName == 'i' || studentName == 'I'){
            iCount++;
        }
        else if (studentName == 'o' || studentName == 'O'){
            oCount++;
        }
        else if (studentName == 'u' || studentName == 'U'){
            uCount++;
        }
    }
    printf("Number of a: %d\n", aCount);
    printf("Number of e: %d\n", eCount);
    printf("Number of i: %d\n", iCount);
    printf("Number of o: %d\n", oCount);
    printf("Number of u: %d\n", uCount);
    return 0;
}
void departmentFinder(long long studentNo){
    long long departmentNo = (studentNo % 1000000) / 1000;
    switch (departmentNo){
    case 401:
        printf("Computer Engineering\n");
        break;
    case 402:
        printf("Computer Engineering\n");
        break;
    case 403:
        printf("Electrical Engineering\n");
        break;
    case 404:
        printf("Electrical Engineering\n");
        break;
    case 405:
        printf("Chemistry Engineering\n");
        break;
    case 406:
        printf("Chemistry Engineering\n");
        break;
    case 407:
        printf("Industrial Engineering\n");
        break;
    case 408:
        printf("Industrial Engineering\n");
        break;
    case 409:
        printf("Mathematical Engineering\n");
        break;
    }
    certificateSpecifier();
}
int certificateSpecifier(void){
    double gpa;
    printf("Please enter your grade (between 0.00-4.00):\n");
    scanf("%f", &gpa);
    for(int attempts = 2; attempts>= 0; attempts--){
        if (attempts == 0){
            printf("No attempts left. Program terminated.");
            return 0;
        }
        if (gpa > 4.00 || gpa < 0.00){
            printf("Try again. You have %d attempt(s) left. Please enter your grade (between 0.00-4.00):\n", attempts);
            scanf("%f", &gpa);
        }
        else if (gpa <= 4.00 && gpa >= 3.50){
            printf("Merit Certificate\n");
            return 0;
        }
        else if (gpa <= 3.49 && gpa >= 3.00){
            printf("Commendation Certificate\n");
            return 0;
        }
        else if (gpa <= 2.99 && gpa >= 2.50){
            printf("Achievement Certificate\n");
            return 0;
        }
        else if (gpa <= 2.49 && gpa >= 0.00){
            printf("No certificate.\n");
            return 0;
        }
    }
}
// student number check YAPILDI
//
// specialityChecker
//
// department finder
// departmentNumber degiskeni hazir, switch kullanilabilir
//
//
//
// certificateSpecifier
//
//
// vowelCounter
