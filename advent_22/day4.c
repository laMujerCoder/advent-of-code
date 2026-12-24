#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

int string_to_int(char *string); 
void range_to_array(int range_array[],int array_size, int num1);
bool check_fully_in_array(int array1[], int array2[], int array1_length, int array2_length);
bool is_small_array_in_big_array(int bigarray[], int smallarray[], int bigarraylength, int smallarraylength);

int main(){
    //initialize variable
    int count =0;// how many paris fully contain another
    const char *delimiters = " -,";

    //Parse through file
    FILE *fptr = fopen("input.txt", "r");
    
    if(fptr == NULL)
    {
        printf("unable to read file");
        return 1;
    }

    char buffer[250];
    while(fgets(buffer, sizeof(buffer), fptr)!= NULL){
        char test_string[sizeof(buffer)];
        strcpy(test_string,buffer); 
        //convert 1 range into array 
        char *stringP = strtok(buffer, delimiters); 
        int elf1num1 = string_to_int(stringP);         
        stringP= strtok(NULL, delimiters);
        int elf1num2 = string_to_int(stringP); 
        
        int array_size= elf1num2 - elf1num1+1;
        int elf1_array[array_size]; 
        range_to_array(elf1_array, array_size,elf1num1);

        int array1_length = array_size;
        

        
        //convert 2nd range into array 
        stringP= strtok(NULL, delimiters); 
        int elf2num1 = string_to_int(stringP); 
        stringP= strtok(NULL, delimiters);
        int elf2num2 = string_to_int(stringP);

        array_size= elf2num2 - elf2num1+1;
        int elf2_array[array_size]; 
        range_to_array(elf2_array, array_size,elf2num1);
        int array2_length = array_size;

        // check if range fully in other range
        bool is_range_fully_in_other = check_fully_in_array(elf1_array, elf2_array, array1_length, array2_length); 
        if(is_range_fully_in_other){
            count++; // increase count if it is
            printf("range: %s and count: %d\n",test_string,count);

        }
    }
    printf("%d", count); 
}

int string_to_int(char *string){
    char *endptr;

    long val = strtol(string, &endptr, 10);

    if((*endptr == '\0' || *endptr == '\n' || *endptr == '\r') && endptr != string){
        int num = (int)val; 
        return num; 
    }

    return 0; 
}

void range_to_array(int range_array[],int array_size, int num1){
    int range_num=num1; 

    for(int i=0; i<array_size; i++){
        range_array[i] = range_num;
        range_num++; 
    }
    
}

bool check_fully_in_array(int array1[], int array2[], int array1_length, int array2_length){
    //check for two of the same ranges 
    if(array1_length== array2_length && array1[0]== array2[0]){
        return true;
    }

    if(array1_length> array2_length){
        return is_small_array_in_big_array(array1, array2, array1_length, array2_length);
    }
    else if(array2_length> array1_length){
        return is_small_array_in_big_array(array2, array1, array2_length, array1_length);
    }
    else{
        return false; 
    }
}

bool is_small_array_in_big_array(int bigarray[], int smallarray[], int bigarraylength, int smallarraylength){

    for(int i =0; i < bigarraylength; i++){
        
        if(bigarray[i] == smallarray[0]){
            int elementspaceleft = bigarraylength- i; 
            if(elementspaceleft >= smallarraylength){
                return true; 
            }
        }
    }
    return false; 
}