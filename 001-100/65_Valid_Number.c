#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#if 0
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

#define START_STATE                     0
#define POSITIVE_NEGATIVE_STATE         1
#define NUMBER_STATE                    2
#define DOT_STATE                       3
#define EXPONENTIAL_STATE               4
#define DOT_NUMBER_STATE                5
#define EXP_POSITIVE_NEGATIVE_STATE     6
#define EXP_NUMBER_STATE                7
#define DOT_EXPONENTIAL_STATE           8
//
// A valid number can be split up into these components (in order):
//
// A decimal number or an integer.
// (Optional) An 'e' or 'E', followed by an integer.
// A decimal number can be split up into these components (in order):
//
// (Optional) A sign character (either '+' or '-').
// One of the following formats:
// One or more digits, followed by a dot '.'.
// One or more digits, followed by a dot '.', followed by one or more digits.
// A dot '.', followed by one or more digits.
// An integer can be split up into these components (in order):
//
// (Optional) A sign character (either '+' or '-').
// One or more digits.
// For example, all the following are valid numbers: ["2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1", "53.5e93", "-123.456e789"],
// while the following are not valid numbers: ["abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53"].
//
bool isNumber(char * s){

  int   State;
  int   Index;
  int   DotStateTime;
  int   ExpStateTime;
  bool  NumStateEnabled;

  State = START_STATE;
  DotStateTime = 0;
  ExpStateTime = 0;
  NumStateEnabled = false;

  for (Index = 0; s[Index] != 0; Index++) {
    if (DotStateTime >= 1 && s[Index] == '.') {
      return false;
    }
    if (ExpStateTime >= 1 && (s[Index] == 'e' || s[Index] == 'E')) {
      return false;
    }
    if (s[Index] == '.') {
      DotStateTime++;
    }
    if (s[Index] == 'e' || s[Index] == 'E') {
      ExpStateTime++;
    }
    if (State == START_STATE) {
      if (s[Index] == '+' || s[Index] == '-') {
        State = POSITIVE_NEGATIVE_STATE;
      } else if (isdigit (s[Index])) {
        State = NUMBER_STATE;
        NumStateEnabled = true;
      } else if (s[Index] == '.') {
        State = DOT_STATE;
      } else {
        return false;
      }
    } else if (State == POSITIVE_NEGATIVE_STATE) {
      if (isdigit (s[Index])) {
        State = NUMBER_STATE;
        NumStateEnabled = true;
      } else if (s[Index] == '.') {
        State = DOT_STATE;
      } else {
        return false;
      }
    } else if (State == NUMBER_STATE) {
      if (isdigit (s[Index])) {
        State = NUMBER_STATE;
        NumStateEnabled = true;
      } else if (s[Index] == '.') {
        State = DOT_STATE;
      } else if (s[Index] == 'e' || s[Index] == 'E' ) {
        State = EXPONENTIAL_STATE;
      } else {
        return false;
      }
    } else if (State == DOT_STATE) {
      if (isdigit (s[Index])) {
        State = DOT_NUMBER_STATE;
      } else if ((s[Index] == 'e' || s[Index] == 'E') && NumStateEnabled) {
        State = DOT_EXPONENTIAL_STATE;
      } else {
        return false;
      }
    } else if (State == DOT_EXPONENTIAL_STATE) {
      if (isdigit (s[Index])) {
        State = DOT_NUMBER_STATE;
      } else if ((s[Index] == '+' || s[Index] == '-') && NumStateEnabled) {
        State = EXP_POSITIVE_NEGATIVE_STATE;
      } else {
        return false;
      }
    } else if (State == DOT_NUMBER_STATE) {
      if (isdigit (s[Index])) {
        State = DOT_NUMBER_STATE;
      } else if (s[Index] == 'e' || s[Index] == 'E') {
        State = EXPONENTIAL_STATE;
      } else {
        return false;
      }
    } else if (State == EXPONENTIAL_STATE) {
      if (s[Index] == '+' || s[Index] == '-') {
        State = EXP_POSITIVE_NEGATIVE_STATE;
      } else if (isdigit (s[Index])) {
        State = EXP_NUMBER_STATE;
      } else {
        return false;
      }
    } else if (State == EXP_POSITIVE_NEGATIVE_STATE) {
       if (isdigit (s[Index])) {
        State = EXP_NUMBER_STATE;
      } else {
        return false;
      }
    } else if (State == EXP_NUMBER_STATE) {
      if (isdigit (s[Index])) {
        State = EXP_NUMBER_STATE;
      } else {
        return false;
      }
    }
  }
  if (!NumStateEnabled &&  State == DOT_STATE) {
    return false;
  }

  if (State != EXP_NUMBER_STATE && State != NUMBER_STATE && State != DOT_NUMBER_STATE && State != DOT_STATE) {
    return false;
  }
  return true;

}
#endif
#if 1
#define DOT_EXPONENTIAL_STATE
//
// A valid number can be split up into these components (in order):
//
// A decimal number or an integer.
// (Optional) An 'e' or 'E', followed by an integer.
// A decimal number can be split up into these components (in order):
//
// (Optional) A sign character (either '+' or '-').
// One of the following formats:
// One or more digits, followed by a dot '.'.
// One or more digits, followed by a dot '.', followed by one or more digits.
// A dot '.', followed by one or more digits.
// An integer can be split up into these components (in order):
//
// (Optional) A sign character (either '+' or '-').
// One or more digits.
// For example, all the following are valid numbers: ["2", "0089", "-0.1", "+3.14", "4.", "-.9", "2e10", "-90E3", "3e+7", "+6e-1", "53.5e93", "-123.456e789"],
// while the following are not valid numbers: ["abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53"].
//
//
// untime
// etails
// ms
// eats 100.00%of users with C
// emory
// etails
// .12MB
// eats 97.47%of users with C
//
bool isNumber(char * s){
  int   Index;
  bool  NumberSeen;
  bool  Eseen;
  bool  DotSeen;

 //
 // 1. Digits (1,2,...,9,0)
 // 2. dot (.)
 // 3. Sign ( +/-)
 // 4. exponentail (e/E)
 // 5. Other (failed case).
 //
  NumberSeen = false;
  Eseen      = false;
  DotSeen    = false;
  for (Index = 0; s[Index] !='\0'; Index++) {
    if (s[Index] <= '9' && s[Index] >= '0') {
      NumberSeen = true;
    } else if (s[Index] == 'e' || s[Index] == 'E') {
      //
      // (1) E must be found after a integer (. or digitals).
      // (2) E cannot appear more than once.
      // condition:
      // Number must found at least once.
      // E cannot be seen over once.
      // the previous character cannot be Sign ( +/-)
      //
      if (!NumberSeen || Eseen || (Index != 0 && (s[Index - 1] == '+' || s[Index - 1] == '-'))) {
        return false;
      }
      Eseen = true;
      //
      // e at end of string is invalid ex: "1e" so set NumberSeen to false to handle this case.
      //
      NumberSeen = false;
    } else if (s[Index] == '.') {
      //
      // (1) Dot cannot appears two times.
      // (2) Dot cannot appears after E and E only can apear once.
      //  If add these two conditions. the dot must after digits or sign.
      //
      if (DotSeen || Eseen) {
        return false;
      }
      DotSeen = true;
    } else if (s[Index] == '+' || s[Index] == '-') {
      //
      // Sign ( +/-) can be
      // 1. at start of string.
      // 2. after exponentail (e/E)
      //
      if (Index != 0 && (s[Index - 1] != 'e' && s[Index -1] != 'E')) {
        return false;
      }
    } else {
      return false;
    }
  }
  return NumberSeen;

}
#endif
int
main (
  void
  )
{
//
//  For example, all the following are valid numbers: ["2", "0089", "-0.1", "+3.14", "4.",
//  "-.9", "2e10", "-90E3", "3e+7", "+6e-1", "53.5e93", "-123.456e789"], while the following are
//  not valid numbers: ["abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53"].
//

  printf ("\"2\" is a valid number ? %s\n", isNumber ("2") ? "True" : "False");
  printf ("\"0089\" is a valid number ? %s\n", isNumber ("0089") ? "True" : "False");
  printf ("\"-0.1\" is a valid number ? %s\n", isNumber ("-0.1") ? "True" : "False");
  printf ("\"+3.14\" is a valid number ? %s\n", isNumber ("+3.14") ? "True" : "False");
  printf ("\"4.\" is a valid number ? %s\n", isNumber ("4.") ? "True" : "False");
  printf ("\"-.9\" is a valid number ? %s\n", isNumber ("-.9") ? "True" : "False");
  printf ("\"2e10\" is a valid number ? %s\n", isNumber ("2e10") ? "True" : "False");
  printf ("\"-90E3\" is a valid number ? %s\n", isNumber ("-90E3") ? "True" : "False");
  printf ("\"3e+7\" is a valid number ? %s\n", isNumber ("3e+7") ? "True" : "False");
  printf ("\"+6e-1\" is a valid number ? %s\n", isNumber ("+6e-1") ? "True" : "False");
  printf ("\"53.5e93\" is a valid number ? %s\n", isNumber ("53.5e93") ? "True" : "False");
  printf ("\"-123.456e789\" is a valid number ? %s\n", isNumber ("-123.456e789") ? "True" : "False");
  printf ("\"46.e3\" is a valid number ? %s\n", isNumber ("46.e3") ? "True" : "False");
  printf ("\"32.e-80123\" is a valid number ? %s\n", isNumber ("32.e-80123") ? "True" : "False");

  printf ("\n=====================================================================\n");
//  not valid numbers: ["abc", "1a", "1e", "e3", "99e2.5", "--6", "-+3", "95a54e53"].
  printf ("\"abc\" is a valid number ? %s\n", isNumber ("abc") ? "True" : "False");
  printf ("\"1a\" is a valid number ? %s\n", isNumber ("1a") ? "True" : "False");
  printf ("\"1e\" is a valid number ? %s\n", isNumber ("1e") ? "True" : "False");
  printf ("\"e3\" is a valid number ? %s\n", isNumber ("e3") ? "True" : "False");
  printf ("\"99e2.5\" is a valid number ? %s\n", isNumber ("99e2.5") ? "True" : "False");
  printf ("\"--6\" is a valid number ? %s\n", isNumber ("--6") ? "True" : "False");
  printf ("\"-+3\" is a valid number ? %s\n", isNumber ("-+3") ? "True" : "False");
  printf ("\"95a54e53\" is a valid number ? %s\n", isNumber ("95a54e53") ? "True" : "False");
  printf ("\".\" is a valid number ? %s\n", isNumber (".") ? "True" : "False");
  printf ("\".e1\" is a valid number ? %s\n", isNumber (".e1") ? "True" : "False");
}