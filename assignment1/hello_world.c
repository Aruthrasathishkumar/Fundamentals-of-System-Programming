// CS531, Assignment 1
 // (Aruthra Sathish Kumar)
 /*
  * Converts distance in miles to kilometers.
  */

#include <stdio.h>              /* printf, scanf function definitions */
#define KMS_PER_MILE 1.609      /* conversion constant */

 int main(void){
  	 double miles,  /* input - distance in miles. */
                 kms;    /* output - distance in kilometers. */

         /* Get the distance in miles. */
         printf("Hello World! Enter the distance in miles> ");
         scanf("%lf", &miles); // “lf” means double or “long float”

         /* Convert the distance to kilometers. */
         kms = KMS_PER_MILE * miles;

         /* Display the distance in kilometers. */
         printf("That equals %f kilometers.\n", kms); // printf: “f” works for both float and double
         
	 return (0);
 }
