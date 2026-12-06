#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void num_of_invalids(char range_string[], long long *num_of_invalids);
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
    // num_of_invalids("1437387916-1437114371", Pinvalid_sum);
    printf("invalid sum: %lld", invalid_sum);

}

void num_of_invalids(char range_string[], long long *invalid_sum){   
    long long first;
    long long second; 
    
    if (sscanf(range_string, "%lld-%lld", &first, &second) != 2) {
        printf("Invalid range: %s\n", range_string);
        return;
    }
    //test
    // printf("%lld\n",first);
    // printf("%lld\n",second);
    printf("string range: %s\n", range_string);
    char num_as_string[20];
    char group1[20];
    char group2[20];
      
    for(long long i = first; i<=second; i++){
        int number_of_digits = num_digits(i);
        // printf("%d\n", number_of_digits);
        // printf("%lld\n", i);
        if (number_of_digits %2==0)
        {
            //convert int back to string
            int group_size = number_of_digits/2; 
            sprintf(num_as_string, "%lld", i);           
            // separate string into 2 equal groups
            strncpy(group1, num_as_string, group_size);
            group1[group_size]= '\0';
            
            strncpy(group2,num_as_string+ group_size, group_size);
            group2[group_size] = '\0';     
            
            // puts(num_as_string);
            // puts(group1);
            // puts(group2);
            //check for repetition
            if (strcmp(group1, group2)==0)
            {
                printf("%s is invalid\n", num_as_string);               
                *invalid_sum += i;
            }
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

