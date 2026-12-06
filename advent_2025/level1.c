#include <stdio.h>
#include <stdlib.h> 
#include <string.h>

int CalculateNewPosition(int current_position, const char rotation[], int *Ppass_zero);

int main(void){
 
FILE *fp = fopen("rotations.txt","r");
char rotation[50];
int position =50;
int pass_zero=0;

if( fp == NULL){
    printf("unable to open file");
    return 1;
}

while(fgets(rotation, sizeof(rotation),fp)!= NULL){
    position = CalculateNewPosition(position, rotation, &pass_zero);
    printf("New Position: %d\n", position);    
    printf("pass zero: %d\n", pass_zero);
}
fclose(fp);


return 0;


}

int CalculateNewPosition(int current_position, const char rotation[] ,int *Ppass_zero){
   
    int rotation_amount = atoi(rotation+1);

    //Check for greater than 100
    if (rotation_amount >= 100){
        int divisible_by_100 = rotation_amount /100;
        rotation_amount = rotation_amount % 100;
        *Ppass_zero = *Ppass_zero + divisible_by_100; 
        
    }
    
    printf("rotation amount is: %d\n", rotation_amount);
    int new_position; 

    //subtract or add according to direction of rotation
    if (rotation[0] == 'L' ){
        new_position = current_position - rotation_amount;
    }
    else if(rotation[0] == 'R'){
        new_position = current_position + rotation_amount;
    }

     
    if(new_position >99){
        new_position = new_position -100; 
        if(current_position!= 0){
            *Ppass_zero = *Ppass_zero + 1;
        }
        return new_position;
    }
    if(new_position < 0){
        //In this case the number would be negative 
        new_position= 100 + new_position; 
        if(current_position!= 0){
            *Ppass_zero = *Ppass_zero + 1;
        }       

        return new_position;
    }

    //Adding clicks
    if(new_position == 0){
        *Ppass_zero = *Ppass_zero + 1;
        
    }
    

    return new_position;

}


