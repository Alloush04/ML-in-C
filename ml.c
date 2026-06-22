#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define train_count  (sizeof(train) / sizeof(train[0]))

float train[][2] = {
    {0,0},
    {1,2},
    {2,4},
    {3,6},
    {4,8},
};


float rand_float(){
    return (float) rand() / (float) RAND_MAX; // number between 0 and 1
}

float cost (float w){
    float result = 0.0f;
    for (size_t i = 0; i < train_count; i++)
    {  
        float x = train[i][0]; // the input number
        float y = x * w; //use the model
        float d = y - train[i][1];// subtract the answer of the model by the real answer, which gives you the error
        result += d*d;// square the error
    }
    result /= train_count;// This calculates the average squared error
    return result;
}

int main() {
    //srand(time(NULL));
    srand(69);

    // y = x*w
    float w = rand_float()*10.f; // rand from 0 and 1 times 10 so now from 0 and 10

    float eps = 1e-3;
    float rate = 1e-3;

    printf("%f\n", cost(w));

    for (size_t i = 0; i < 500; i++){ // Keep changing w until the cost becomes small
        float dcost = (cost(w + eps) - cost(w))/eps;//If I increase w slightly, does the cost go up or down?
        w -= rate*dcost; //takes a small step downhill.
        printf("cost = %f, w = %f\n", cost(w), w);
    }
    printf("-----------------------------\n");
    printf("%f\n", w);
    return 0;
}