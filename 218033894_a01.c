#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <fcntl.h>
#include <ctype.h>
#include <sys/wait.h>


#define STANDARD_SIZE 4096 


//Function signatures
void writeOutput(char* command, char* output);


void main(int argc, char* argv[]) {
    
   //Argument inputs check
   if(argc != 2){
    printf("No argument inputed");
    exit(1);
   }
   
    //File pointer
    FILE* inFile = NULL;
    FILE* filePtr;
   
    //Open input file
    filePtr = fopen(argv[1], "r");
    if(filePtr == NULL){
        printf("Cannot open file\n");
        exit(1);
    }
    
    

    //Number of lines in file
    int lines = 1;
    char letter = getc(filePtr);
    while(letter != EOF){
        if(letter == '\r' && ((letter = getc(filePtr)) == '\n')){
            lines = lines + 1;
        }
        letter = getc(filePtr);
    }
    fclose(filePtr);
    //printf("The number of lines in the input file are: %d\n", lines);
    
    //Dynamic array  
    char **inputs;
    inputs = malloc(lines * sizeof(char *));
    char *sentence = malloc(STANDARD_SIZE * sizeof(char));


    //Gathering and storing the lines from the input file
    int holder = 0;
    inFile = fopen(argv[1],"r");
    size_t len = 0; 
    int j;
    for (j = 0; j < lines; j++){
        int ErrorCheck = getline(&sentence, &len, inFile);
        if(ErrorCheck != -1){
            holder = strlen(sentence);
            if(!(j == (lines - 1))){
                sentence[holder - 1] = '\0';
            }
            inputs[j] = malloc(holder * sizeof(char));
            strcpy(inputs[j], sentence);
        }
    }

    //Dynamic array tester
    // printf("\n\nPrinting inputs array:\n\n");
    // int k;
    // for(k = 0; k < lines; k++){
    //     printf("inputs[%d] = %s\n", k, inputs[k]);
    // }
    
    
    fclose(inFile);
    free(sentence);

    
    int pd[2];


    //Loop Process
    //printf("\n\n\tOutputs below\n\n\n");
    int i;
    for(i = 0; i < lines; i++) {

         //Pipe init
        if(pipe(pd) == -1){
            exit(1);
        }

        //Replicating **inputs array
        char **holder = inputs;

        //Checking **holder
        int inputLength = strlen(holder[i]);
    //printf("The length of the holder[%d] = %d\n", i, inputLength);

        //Creating array and populating commandLineArg
        char commandLineArg[inputLength];
        int x;
        for (x = 0; x < inputLength; x++){
            commandLineArg[x] = *(holder[i] + x);
        }
        commandLineArg[inputLength] = '\0';
    //printf("commandLineArg = %s\n", commandLineArg);

        //Word counter 
        int wordCounter = 0;
        int secondWordCounter = 0;
        int pos = 0, pos2 = 0;
        int y;
        for (y = 0; y < inputLength+1; y++){
            if(commandLineArg[y] == ' '||commandLineArg[y] == '\0'){
                wordCounter++;
            }
        }
        wordCounter++;

        
        //Parsing comand array
        char **command = malloc(wordCounter * sizeof(char *));
        int h;
        for (h = 0; h < wordCounter; h++){
            int defSize = 10;
            command[h] = malloc(defSize * sizeof(char));
        }
        wordCounter = wordCounter - 1;
        command[wordCounter] = '\0';

        // printf("The wordCounter = %d\n", wordCounter);

        int f = 0;
        int firstPos;
        int posCounter = 0;
        for (f = 0; f < inputLength+1; f++){
            if(commandLineArg[f] == ' '||commandLineArg[f] == '\0'){
                ++posCounter;
                if(posCounter == 1){
                    firstPos = pos2;
                }
                command[secondWordCounter][pos2] = '\0';
                secondWordCounter++;
                pos2 = 0;
            } else {
                command[secondWordCounter][pos2] = commandLineArg[f];
                pos2++;
            }
        }
        

        // //Testing command
        // int test;
        // for(test = 0; test < wordCounter + 1; test++){
        //     printf("The words parsed =\n\t %s \n\n\n", command[test]);
        // }

        // if(command[wordCounter] == 0){
        //         printf("Success, null character has been added\n");
        // }
        
        
        
        //Testing break point
        //printf("\nForking process below\\n\n");

        //Entering forking
        pid_t pid = fork();
        if(pid < 0){
            printf("\n\tFork failed\n");
            exit(1);
        }else if(pid == 0){

            //Child
            
            // //Debugging for command array
            // int jk = firstPos+1;
            // char hodl[jk];
            // int yu;
            // for(yu = 0; yu < jk; yu++){
            //     hodl[yu] = command[0][yu];
            // }
            // // hodl[jk] = "\0";

            // printf("\nIn child with it => %s\n", hodl);
            // printf("\nLength is => %d\n", jk);
            
            // //We know that the command array is proper from below
            // int han;
            // for(han = 0; han < wordCounter + 1; han++){
            //     printf("The words parsed =\n\t %s \n\n\n", command[han]);
            // }            

            close(pd[0]);
            dup2(pd[1], 1);
            close(pd[1]);
            int ret;

            //Exec
            ret = execvp(command[0], command);
            
            //Error testing
            if(ret == -1) exit(1);
            printf("\n\tError in exec()\n");

        } else{

            //Parent
            wait(NULL);
            //printf("\nWe in parent with it\n");

            close(pd[1]);

            //Storing output
            char output[STANDARD_SIZE];
            read(pd[0], output, sizeof(char)*STANDARD_SIZE);
            
            //Cleaning the output
            int index = 0;
            char letter = output[index];
            while(letter != '\0'){
                index++;
                letter = output[index];
            }
            output[index-1] = '\0';
            output[index] = '\n';
            //printf("\nLength = %d = %ld\n", index+1, strlen(output));
            
            //Closing everything
            close(pd[1]);
            close(pd[0]);
            //printf("\nOutput:\n%s\n", output);

            //writeOutput function
            writeOutput(commandLineArg, output);


            // free(holder);
            // free(command);
        }


    

    }
    //Make sure all pointers/malloc are closed and freed
    free(inputs);

   
    }

void writeOutput(char* command, char* output) {
    printf("The output of: %s : is\n", command);
    printf(">>>>>>>>>>>>>>>\n%s<<<<<<<<<<<<<<<\n", output);
}