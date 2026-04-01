#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MaxSize 50
#define insert 11
#define remove 10

// head -> next will be the Top pointer ;
struct stack {
    char string[MaxSize];
    int op;
    int index;
    struct stack *next;
};
// head -> next will be the first pointer ;
struct Q {
    char string[MaxSize];
    struct Q *next;
    struct Q *rear;
};

// this code to create a stack
struct stack *createStack() {
    struct stack *S = (struct stack *) malloc(sizeof(struct stack));
    if (S == NULL) {
        printf("out of memory!");
    }
    S->next = NULL;
    return S;
}

// this code do the insert first (push) operation of the stack
void push(struct stack *S, char string[], int index, int op) {
    struct stack *newNode = (struct stack *) malloc(sizeof(struct stack));
    if (newNode == NULL) {
        printf("out of memory!");
    }
    if (S->next == NULL) {
        newNode->next = NULL;
        strcpy(newNode->string, string);
        newNode->index = index;
        newNode->op = op;
        S->next = newNode;
    } else {
        newNode->next = S->next;
        strcpy(newNode->string, string);
        newNode->index = index;
        newNode->op = op;
        S->next = newNode;
    }
}

// this code do the remove first (pop) operation of the stack
void *pop(struct stack *S) {
    if (S->next != NULL) {
        struct stack *temp = S->next;
        S->next = temp->next;
        free(temp);
    }
}

struct Q *createQ() {
    struct Q *q = (struct Q *) malloc(sizeof(struct Q));
    if (q == NULL) {
        printf("out of memory!");
    }
    q->next = NULL;
    return q;
}

// this code do the insert first (enQueue) operation of the queue
void enQueue(struct Q *q, char string[]) {
    struct Q *newNode = (struct Q *) malloc(sizeof(struct Q));
    if (newNode == NULL) {
        printf("out of memory!");
    }
    if (q->next == NULL) {
        q->next = newNode;
        newNode->next = NULL;
        strcpy(newNode->string, string);
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        newNode->next = NULL;
        strcpy(newNode->string, string);
        q->rear = newNode;
    }
}

// this code do the remove first (enQueue) operation of the queue
void deQueue(struct Q *q) {
    if (q->next != NULL) {
        struct Q *temp = q->next;
        q->next = q->next->next;
        free(temp);
    }
}
/*
this method i create to :
 1 - avoid the problem of using gets(); after scanf();
 2 - avoid the infinite loop cased if any user enter characters or world instead of numbers
 */
void clearTrach() {
    char notwanted[MaxSize];
    gets(notwanted);
}

// this code return number of characters in file
int fileSize() {
    FILE *file;
    file = fopen("input.txt", "r");
    int count = 0;
    char temp;
    while (fscanf(file, "%c", &temp) != EOF) {
        count++;
    }
    fclose(file);
    return count;
}

// this code create an array based on the input file size
char *creatArray() {
    int size = fileSize();
    char *Data = (char *) malloc(size);
    Data[size - 1] = '\0';
    return Data;
}

// this code is to load the text from the  input file
char *loadInputFile(char *Data) {
    FILE *file;
    file = fopen("input.txt", "r");
    char temp[MaxSize];
    int flag = 0;
    while (fscanf(file, "%s", temp) != EOF) {

        if (flag == 0) {
            strcpy(Data, temp);
            strcat(Data, " ");
            flag++;
        } else {
            strcat(Data, temp);
            strcat(Data, " ");

        }
    }
    Data[strlen(Data) - 1] = '\0';
    fclose(file);
    return Data;
}

// this code to insert any string in any index you want
char *insertWord(char *Data, char string[], int index) {
    if (index == -1) {
        char *temp = (char *) malloc(strlen(Data) + strlen(string) + 1);

        if (temp == NULL) {
            printf("no memory");
        }
        strcpy(temp, Data);
        strcat(temp, string);
        strcpy(Data, temp);
        free(temp);
        return Data;
    } else {
        index--;
        int tempSize = strlen(Data);
        char first[tempSize], second[tempSize];

        for (int i = 0; i < index; i++) {
            first[i] = Data[i];
        }
        first[index] = '\0';

        for (int i = index; i <= strlen(Data); i++) {
            second[i - index] = Data[i];
        }

        char *temp = (char *) malloc(strlen(first) + strlen(string) + strlen(second) + 1);

        if (temp == NULL) {
            printf("no memory");
        }
        strcpy(temp, first);
        strcat(temp, string);
        strcat(temp, second);
        strcpy(Data, temp);
        free(temp);
        return Data;
    }
}

// this code to do the insert operation by using queue and the last function and its push the data to undo stack
char *insertToText(char *Data, struct stack *Undo) {
    struct Q *myQ = createQ();
    char enterdText[1000];
    int index, numberOfWords, flag1 = 0, flag2 = 0;
    printf("\n\nEnter text to add(you can add space before or after the word you want to insert) : ");
    gets(enterdText);
    // i do this method because strtok method will remove the spaces that the user will enter in the first and the last of the code
    if (enterdText[0] == '*' || enterdText[strlen(enterdText) - 1] == '*') {
        if (enterdText[0] == '*') {
            flag1 = 1;
        } else {
            flag2 = 1;
        }
    }
    if (enterdText[0] == ' ' || enterdText[strlen(enterdText) - 1] == ' ') {
        if (enterdText[0] == ' ') {
            enterdText[0] = '*';
        } else {
            enterdText[strlen(enterdText) - 1] = '*';
        }
    }
    char *ptr = strtok(enterdText, " ");
    if (enterdText[0] == '*' && flag1 != 1) {
        enterdText[0] = ' ';
    }
    numberOfWords = 0;
    while (ptr != NULL) {

        enQueue(myQ, ptr);
        ptr = strtok(NULL, " ");
        numberOfWords++;
    }
    printf("\nEnter the index you want to add in (if you want to add it last enter -1) : ");
    scanf("%d", &index);
    clearTrach();
    if ((index <= strlen(Data) && index >= 1) || index == -1) {
        for (int i = 0; i < numberOfWords; i++) {
            if (!(myQ->next == myQ->rear)) {
                strcat(myQ->next->string, " ");
            } else {
                if (myQ->next->string[strlen(myQ->next->string) - 1] == '*' && flag2 != 1) {
                    myQ->next->string[strlen(myQ->next->string) - 1] = ' ';
                }
            }
            int len = strlen(myQ->next->string);
            Data = insertWord(Data, myQ->next->string, index);
            push(Undo, myQ->next->string, index, insert);
            if (index != -1) {
                index = index + len;
            }
            deQueue(myQ);
        }
    } else {
        printf("\nMax index for the loaded text is %d\nPlease Try again index from (1 - %d)\n\n", strlen(Data),strlen(Data));
        return Data;
    }
    printf("The text has been inserted\n");
    free(myQ);
    return Data;
}

// i do this function to avoid any problem in the delete first Occurrence and make sure to do the delete op 100%
int findIndex(char *Data, char string[]) {
    int index;
    char *foundPos = strstr(Data, string);
    if (foundPos != NULL) {
        index = strlen(foundPos) - strlen(Data);
        index = index * (-1);
        index = index + 1;
        return index;
    }
}

// this code to delete first Occurrence in the text but its start from the index that send to it
char *delAtIndex(char *Data, char string[], int index) {
    if (index != -1) {
        index = index - 1;
    } else {
        index = strlen(Data) - strlen(string);
    }
    char *word = strstr(Data, string);
    if (word != NULL) {
        int lenToRemove = strlen(string);
        int lenData = strlen(Data);
        int i = (index);
        while (i + lenToRemove <= lenData) {
            Data[i] = Data[i + lenToRemove];
            i++;
        }
        Data[i] = '\0';

    }
    return Data;
}

// this code to do the delete operation by using queue and the last function and its push the data to undo stack
char *RemoveString(char *Data, char string[], struct stack *Undo) {
    printf("\n\nEnter the text you want remove: ");
    gets(string);
    char *substring = strstr(Data, string);
    if (substring != NULL) {
        // same method that i used in insert function
        int flag1 = 0, flag2 = 0;
        if (string[0] == '*' || string[strlen(string) - 1] == '*') {
            if (string[0] == '*') {
                flag1 = 1;
            } else {
                flag2 = 1;
            }
        }
        if (string[0] == ' ' || string[strlen(string) - 1] == ' ') {
            if (string[0] == ' ') {
                string[0] = '*';
            } else {
                string[strlen(string) - 1] = '*';
            }
        }
        struct Q *myQ = createQ();
        char *ptr = strtok(string, " ");
        if (string[0] == '*' && flag1 != 1) {
            string[0] = ' ';
        }
        while (ptr != NULL) {
            enQueue(myQ, ptr);
            ptr = strtok(NULL, " ");
        }
        while (myQ->next != NULL) {
            if (myQ->next != myQ->rear) {
                strcat(myQ->next->string, " ");
            } else {
                if (myQ->next->string[strlen(myQ->next->string) - 1] == '*' && flag2 != 1) {
                    myQ->next->string[strlen(myQ->next->string) - 1] = ' ';
                }
            }
            int index = findIndex(Data, myQ->next->string);
            Data = delAtIndex(Data, myQ->next->string, index);
            push(Undo, myQ->next->string, index, remove);
            deQueue(myQ);
        }
        free(myQ);
        printf("The text has been deleted\n");
        return Data;
    } else {
        printf("\n\nThis text is not exist\n");
        return Data;
    }

}

// this method to do the undo operation
char *UndoOp(char *Data, struct stack *Undo, struct stack *Redo) {
    if (Undo->next->op == insert) {
        Data = delAtIndex(Data, Undo->next->string, Undo->next->index);
        push(Redo, Undo->next->string, Undo->next->index, Undo->next->op);
        pop(Undo);

    } else {
        Data = insertWord(Data, Undo->next->string, Undo->next->index);
        push(Redo, Undo->next->string, Undo->next->index, Undo->next->op);
        pop(Undo);
    }
    return Data;
}

// this code to do the redo operation
char *RedoOp(char *Data, struct stack *Undo, struct stack *Redo) {
    if (Redo->next->op == remove) {
        Data = delAtIndex(Data, Redo->next->string, Redo->next->index);
        push(Undo, Redo->next->string, Redo->next->index, Redo->next->op);
        pop(Redo);

    } else {
        Data = insertWord(Data, Redo->next->string, Redo->next->index);
        push(Undo, Redo->next->string, Redo->next->index, Redo->next->op);
        pop(Redo);
    }
    return Data;


}

// this code will print the undo stack
void undoPrint(struct stack *Undo) {
    if (Undo->next != NULL) {
        struct stack *new = createStack();
        printf("\n\nUndo Stack :\n");
        while (Undo->next != NULL) {
            printf("(%s)    ", Undo->next->string);
            if (Undo->next->op == insert)
                printf("Insert  ");
            else
                printf("Remove  ");
            printf("%d\n", Undo->next->index);
            push(new, Undo->next->string, Undo->next->index, Undo->next->op);
            pop(Undo);

        }
        while (new->next != NULL) {
            push(Undo, new->next->string, new->next->index, new->next->op);
            pop(new);
        }
        free(new);
    } else {
        printf("\n\nThe Undo stack is Empty\n\n");
    }
}

// this code will print the redo stack
void redoPrint(struct stack *Redo) {
    if (Redo->next != NULL) {
        struct stack *new = createStack();
        printf("\n\nRedo Stack :\n");
        while (Redo->next != NULL) {
            printf("(%s)    ", Redo->next->string);
            if (Redo->next->op == insert)
                printf("Insert  ");
            else
                printf("Remove  ");
            printf("%d\n", Redo->next->index);
            push(new, Redo->next->string, Redo->next->index, Redo->next->op);
            pop(Redo);

        }
        while (new->next != NULL) {
            push(Redo, new->next->string, new->next->index, new->next->op);
            pop(new);
        }
        free(new);
    } else {
        printf("\n\nThe Redo stack is Empty\n\n");
    }
}

// this method to free stacks after end the program
void freeStacks(struct stack *Undo, struct stack *Redo) {
    while (Undo->next != NULL) {
        pop(Undo);
    }
    free(Undo);
    while (Redo->next != NULL) {
        pop(Redo);
    }
    free(Redo);
}

// this method to save the changes to input file
void saveToOutput(char *Data) {
    FILE *file;
    file = fopen("output.txt", "w");
    fprintf(file, "%s", Data);
    fclose(file);
}

int main() {
    // i create to arrays of char one for print operation and other to store the text to the system
    char *Data = creatArray();
    int SOF = fileSize();
    char toPrint [SOF];
    struct stack *Undo = createStack();
    struct stack *Redo = createStack();
    int op = 0, flag = 0;
    // this array to read the string to remove
    char str[strlen(Data)];
    while (op != 9) {
        printf("\n///////////////////////////Main Menu///////////////////////////");
        printf("\n1. Load the input file which contains the initial text.\n2. Print the loaded text.\n3. Insert strings to the text.\n4. Remove strings from the text.\n5. Perform Undo operation\n6. Perform Redo operation\n7. Print the Undo Stack and the Redo stack\n8. Save the updated text to the output file.\n9. Exit\n");
        printf("\nSelect an operation : ");
        scanf("%d", &op);
        clearTrach();
        printf("\n///////////////////////////////////////////////////////////////");
        switch (op) {
            case 1:
                if (flag != 1) {
                    Data = loadInputFile(Data);
                    strcpy(toPrint,Data);
                    printf("\n\nThe text has been loaded\n");
                    flag = 1;
                } else {
                    printf("\n\nThe text is already loaded\n");
                }
                break;
            case 2:
                if (flag == 1) {
                    printf("\n\n%s\n", toPrint);
                } else {
                    printf("\n\nPlease load the text first\n");
                }
                break;
            case 3:
                if (flag == 1) {
                    Data = insertToText(Data, Undo);
                    printf("The text so far is :\n%s\n", Data);
                } else {
                    printf("\n\nPlease load the text first\n");
                }

                break;
            case 4:
                if (flag == 1) {
                    Data = RemoveString(Data, str, Undo);
                    printf("The text so far is :\n%s\n", Data);
                } else {
                    printf("\n\nPlease load the text first\n");

                }
                break;
            case 5:
                if (Undo->next != NULL) {
                    Data = UndoOp(Data, Undo, Redo);
                    printf("The Undo operation has done successfully\n");
                    printf("The text so far is :\n%s\n", Data);
                } else {
                    printf("\n\nTheir is no operation to undo!!!\n");
                }

                break;
            case 6:
                if (Redo->next != NULL) {
                    Data = RedoOp(Data, Undo, Redo);
                    printf("The Redo operation has done successfully\n");
                    printf("The text so far is :\n%s\n", Data);
                } else {
                    printf("\n\nTheir is no operation to redo!!!\n");
                }
                break;
            case 7:
                undoPrint(Undo);
                printf("\n");
                redoPrint(Redo);
                break;
            case 8:
                if (flag == 1) {
                    saveToOutput(Data);
                    printf("\n\nThe text has been saved to output file\n");
                } else {
                    printf("\n\nPlease load the text first\n");

                }
                break;
            case 9:
                printf("\n\nloading.....\nThanks for using my program\nGodBye\n");
                break;
            default:
                printf("\n\nPlease try again\n");
                printf("Please enter a number from 1 to 9 relative to the number of existing transactions\n\n");
                break;
        }
        if (op != 9 )
                op = 0;

    }
    free(Data);
    free(toPrint);
    freeStacks(Undo, Redo);
    return 0;
}