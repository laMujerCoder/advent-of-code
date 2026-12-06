#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void num_of_invalids(char range_string[], long long *invalid_sum);
int num_digits(long long num);

int main(void){

    FILE *fp = fopen("ranges.txt", "r");

    if( fp == NULL){
        printf("Unable to open file");
        return 1;
    }

    //variable initiation
    char ranges[500];
    char *token;
    long long invalid_sum =0;
    long long *Pinvalid_sum= &invalid_sum;
    char *save_ptr_outer; 

    fgets(ranges, sizeof(ranges), fp);

    //start parsing through string
    token = strtok_r(ranges, ",", &save_ptr_outer);
    //num_of_invalids(token, Pinvalid_sum);

    if(token ==NULL){
        printf("empty string!");
        return 1;
    }
    
    while(token){    
        
        num_of_invalids(token, Pinvalid_sum);
    
        token = strtok_r(NULL, ",", &save_ptr_outer);           
    }
     //num_of_invalids("1188511885-1188511885", Pinvalid_sum);
    printf("invalid sum: %lld", invalid_sum);

}


void num_of_invalids(char range_string[], long long *invalid_sum){   
    long long first;
    long long second; 
    puts(range_string);
    if (sscanf(range_string, "%lld-%lld", &first, &second) != 2) {
        printf("Invalid range: %s\n", range_string);
        return;
    }
    char num_as_string[20];

    //loop through range
    for(long long i = first; i<=second; i++){
        int number_of_digits = num_digits(i);
        char num_as_string[2];
        sprintf(num_as_string, "%lld", i);   
        //puts(num_as_string);
        bool invalid = false; 
        
        // loop through all digits in array
        for(int j=number_of_digits; j>1; j--){
            int remainder = number_of_digits % j; 
            // if number is equally disible by a number check for patterns size of that number
            if(remainder ==0 && !invalid){
              int num_of_units = number_of_digits/j;
              char test_string[(num_of_units+1)];
              char loop_string[num_of_units+1];
              bool repeated_pattern = true;
              
              strncpy(test_string, num_as_string, num_of_units);
              test_string[num_of_units] = '\0';
               
              //puts(test_string);
              //printf("number of units: %d number of digits %d\n", num_of_units, number_of_digits);
              
                for( int i =num_of_units; i <number_of_digits; i += num_of_units){
                    
                    strncpy(loop_string, num_as_string +i, num_of_units);
                    loop_string[num_of_units] = '\0';
                    //puts(loop_string);
                    //printf("test_string: %s loop_string: %s\n", test_string, loop_string);
                    int test = strcmp(test_string, loop_string);
                    if(strcmp(test_string, loop_string)!=0){
                    repeated_pattern = false; 
                    }       
                    if(((i+num_of_units)==number_of_digits)&& repeated_pattern){
                        printf("test:");
                        puts(num_as_string);
                        invalid=true;
                    }         
                }          
            }            
        }
        if(invalid){
            printf("%s is invalid\n", num_as_string);               
                *invalid_sum += i;
            }
        
    }
        
 }


int num_digits(long long num){
    int count =0;
    if(num ==0){
        return 1;
    }

    while(num !=0){
        num /=10;
        count ++;
    }
    return count;
}