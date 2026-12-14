// Group Members:
// 260401075 - Kazým Özkaya
// 260401054 - Hüsnanur Karateke

#include <stdio.h>
#include <stdlib.h>

int specialityChecker(long long studentNo);
void departmentFinder(long long studentNo);
void certificateSpecifier(void);
void vowelCounter(void);

int main(void) {
  long long studentNumber, tempNumber;
  long long firstDigitFromTheLeft, departmentNumber, lastTwoDigits;
  int digitCount, sumOfSevenDigits;
  do {

    printf("Enter a Student Number (-1 to exit!): ");
    studentNumber = -2;
    scanf("%lld", &studentNumber);
    //flush leftover input
    int inputChar;
    while ((inputChar = getchar()) != '\n' && inputChar != EOF) {
    }

    if (inputChar == EOF && studentNumber == -2)
      return 0;

    if (studentNumber == -1)
      continue;
    if (studentNumber < 0) {
      printf("Invalid Student Number! ");
      continue;
    }

    // DIGIT COUNT CHECK
    digitCount = 0;
    firstDigitFromTheLeft = 0;
    tempNumber = studentNumber;
    while (tempNumber != 0) {
      firstDigitFromTheLeft = tempNumber % 10;
      tempNumber /= 10;
      digitCount++;
    }

    if (digitCount != 9) {
      printf("Invalid Student Number! ");
      continue;
    }

    // leftmost digit even/odd check
    if (firstDigitFromTheLeft % 2 == 1) {
      printf("Invalid Student Number! ");
      continue;
    }
    // leftmost third number check
    if ((studentNumber / 1000000 % 10) != 0) {
      printf("Invalid Student Number! ");
      continue;
    }

    // department number check
    tempNumber = studentNumber;
    tempNumber /= 1000; // remove the last three digits
    tempNumber %= 1000; // get the last three digits
    departmentNumber = tempNumber;

    if (!((departmentNumber > 400) && (departmentNumber < 410))) {
      printf("Invalid Student Number! ");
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

    // last two digits check
    lastTwoDigits = studentNumber % 100;

    if (lastTwoDigits != sumOfSevenDigits) {
      printf("Invalid Student Number! ");
      continue;
    }

    if (specialityChecker(studentNumber) == 1) {
      printf("The entered student number is special!\n");
      departmentFinder(studentNumber);
    } else {
      printf("The entered student number is not special!\n");
      vowelCounter();
    }
    return 0;

  } while (studentNumber != -1);
}
// checks if the student number is special using the 5th digit rule
int specialityChecker(long long studentNo) {
  long long firstDigit, lastTwoDigits, fifthDigit;
  int onesDigitOfTheProduct;
  firstDigit = studentNo / 100000000;
  fifthDigit = (studentNo / 10000) % 10;
  lastTwoDigits = studentNo % 100;
  onesDigitOfTheProduct =
      ((firstDigit + lastTwoDigits) * abs((int)(firstDigit - lastTwoDigits))) %
      10;
  if (onesDigitOfTheProduct == fifthDigit) {
    return 1;
  } else {
    return 0;
  }
}
// counts English vowels in the full name
void vowelCounter(void) {
  int studentName;
  int aCount = 0;
  int eCount = 0;
  int iCount = 0;
  int oCount = 0;
  int uCount = 0;
  printf("Enter Full Name (with English letters only):\n");

  while ((studentName = getchar()) != '\n' && studentName != EOF) {
    if (studentName == 'a' || studentName == 'A') {
      aCount++;
    } else if (studentName == 'e' || studentName == 'E') {
      eCount++;
    } else if (studentName == 'i' || studentName == 'I') {
      iCount++;
    } else if (studentName == 'o' || studentName == 'O') {
      oCount++;
    } else if (studentName == 'u' || studentName == 'U') {
      uCount++;
    }
  }
  printf("Number of a: %d\n", aCount);
  printf("Number of e: %d\n", eCount);
  printf("Number of i: %d\n", iCount);
  printf("Number of u: %d\n", uCount);
  printf("Number of o: %d\n", oCount);
  return;
}
// prints department from middle three digits and checks certificate
void departmentFinder(long long studentNo) {
  long long departmentNo = (studentNo % 1000000) / 1000;
  switch (departmentNo) {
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
  default:
    printf("error\n");
    return;
  }
  certificateSpecifier();
}
// asks for gpa (max 3 tries) and prints certificate
void certificateSpecifier(void) {
  double gpa = -1.0;
  printf("Enter the grade between 0.00-4.00:\n");
  scanf("%lf", &gpa);
  for (int attempts = 2; attempts >= 0; attempts--) {
    if (gpa > 4.00 || gpa < 0.00) {
      if (attempts == 0) {
        printf("No attempts left. Program terminated.\n");
        return;
      }
      printf("Try again. You have %d attempt(s) remaining. Enter the grade between 0.00-4.00:\n", attempts);
      // flush leftover input before retrying
      int inputChar;
      while ((inputChar = getchar()) != '\n' && inputChar != EOF) { // Emptying the buffer in case letters were put in
      }
      gpa = -1.0;
      scanf("%lf", &gpa);
    } else if (gpa >= 3.50) {
      printf("Merit Certificate\n");
      return;
    } else if (gpa >= 3.00) {
      printf("Commendation Certificate\n");
      return;
    } else if (gpa >= 2.50) {
      printf("Achievement Certificate\n");
      return;
    } else {
      printf("No Certificate\n");
      return;
    }
  }
}
