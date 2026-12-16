#include <stdio.h>
#include <stdlib.h>


void print_array(int *arr){
    for (int i=0;i<10;i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(){
    int *p = malloc(10 * sizeof(int));

    int *p2 = calloc(10, sizeof(int));

    print_array(p);
    print_array(p2);
    return 0;
}
