//Project 2
//Name: Arman Imam

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/*
    M, N
    M = number of bits: large table
    N = Global history (N global outcomes)

    GHB = Global History Branch/Register
*/



int main(int argc, char *argv[])
{
    int M;
    int N;

    if (strcmp(argv[1], "gshare") != 0) {
        printf("Only gshare is supported\n");
        return 1;
    }

    M = atoi(argv[2]); 
    N = atoi(argv[3]);
    FILE *file = fopen(argv[4], "r");

    int size_of_table = 1 << M; //pow(2, M)
    int M_TABLE[size_of_table];
    int GHB = 0; //Global History Branch/register,  N-bits

    double mispredict = 0;
    double count = 0; 

    int PREDICTION;
    int index;

    //If file didn't open
    if(!file) return 1;


    // Initialize each entry to 2, 1
    for(int i = 0; i < size_of_table; i++)
        M_TABLE[i] = 2;
    

    //Read until end of file
    while(!feof(file))
    {
        unsigned long long int PC;   //75400fe8
        char OUTCOME; //n
        fscanf(file, "%llx %c", &PC, &OUTCOME); //retrieves data

        // delete first two bit     2^M
        int M_INDEX = (PC >> 2) % (1 << M); //Takes PC, and gets rid of offset, and takes lowest M bits

        //Bimodal, GHB not needed
        if(N == 0){
            index = M_INDEX;
            PREDICTION = M_TABLE[index]; //Takes current prediction at this index
        }
        else{
            int edited_GHB = GHB << (M-N);  //Adds approriate amount of zeroes to the right of GHR
            index = M_INDEX ^ edited_GHB; //index of pattern history table
            PREDICTION = M_TABLE[index]; //Takes current prediction at this index
        }

        // Compare prediction with outcome, and increment stats
        // Make sure after updating table entry, it doesn’t exceed 3 or less than 0

        //'t'
        if (OUTCOME == 't'){
            //stays under 3
            if(PREDICTION < 3)
                M_TABLE[index]++;
            
            //Check for mispredict
            if(PREDICTION == 0 || PREDICTION == 1)
                mispredict++;

            //update GHB
            if(N != 0)
                GHB = (GHB >> 1) + (1 << N-1); //1x
        }
        
        //'n'
        else{ 
            //stays above 0
            if(PREDICTION > 0)
                M_TABLE[index]--;

            //Check for mispredict
            if(PREDICTION == 2 || PREDICTION == 3)
                mispredict++;

            //update GHB
            if(N != 0)
                GHB = GHB >> 1; //0x
        }

        count++;
    }
    //At this point, we've reached the end of the file

    double ratio = 100.0 * (mispredict / count);
    printf("%d %d %.2f\n", M, N, ratio);


}