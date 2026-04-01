#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define Size 50
#define Int_Max 2147483647

// this node (node_t) will store the towns and their population
struct node_t
{
    int population;
    char town[Size];
    struct node_t *next;
    struct node_t *prev;
};
// this node (node_d) will store the districts
struct node_d
{
    char district[Size];
    struct node_t *next;
    struct node_d *down;
    struct node_d *up;
};
/////////////////////////////////////
// this two nodes for radix sort code
// this node will store the districts tempreraly while sorting procece
struct sortnode
{
    char string[Size];
    struct sortnode *next;
    struct node_t *townList;
};
// this node will store all char. form a to z and one special char
struct charnode
{
    char letter;
    struct charnode *down;
    struct sortnode *next;
};
/////////////////////////////////////
// this will make towns list
struct node_t *createTownList()
{
    struct node_t *townHead = (struct node_t *)malloc(sizeof(struct node_t));
    if (townHead == NULL)
    {
        printf("out of memory!");
    }
    townHead->next = NULL;
    townHead->prev = NULL;
    return townHead;
}
// this will makr districts list
struct node_d *createDistrictList()
{
    struct node_d *districtHead = (struct node_d *)malloc(sizeof(struct node_d));
    if (districtHead == NULL)
    {
        printf("out of memory!");
    }
    districtHead->up = NULL;
    districtHead->down = NULL;
    return districtHead;
}
// this method to give me the size of districts list
int numOfDistrict(struct node_d *head)
{
    struct node_d *temp1 = head;
    int count = 0;
    while (temp1->down != NULL)
    {
        temp1 = temp1->down;
        count++;
    }
    return count;
}
// this methon to insert last an new town
void insertTown(int population, char name[], struct node_t *head)
{
    struct node_t *newTown = (struct node_t *)malloc(sizeof(struct node_t));
    struct node_t *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newTown;
    newTown->prev = temp;
    newTown->next = NULL;
    newTown->population = population;
    strcpy(newTown->town, name);
}
// this method will insert an new district and connect it to new empty town and it will return where we insert is to know where town list head is
struct node_d *insertNewDistrict(char name[], struct node_d *head)
{
    struct node_d *newDistrict = (struct node_d *)malloc(sizeof(struct node_d));
    struct node_d *temp = head;
    while (temp->down != NULL)
    {
        temp = temp->down;
    }
    temp->down = newDistrict;
    newDistrict->up = temp;
    newDistrict->down = NULL;
    strcpy(newDistrict->district, name);
    struct node_t *townHead = createTownList();
    newDistrict->next = townHead;
    return newDistrict;
}
////////////////////////////////////////////////////
// this two function to check the repeatability for towns and districts list
int repeatabilityCheck(struct node_d *head, char name[Size])
{
    struct node_d *temp = head->down;
    int flag = 0;
    while (temp != NULL)
    {
        if ((stricmp(temp->district, name)) == 0)
        {
            flag = 1;
            break;
        }
        temp = temp->down;
    }
    return flag;
}
int repeatabilityCheckforTowns(struct node_t *head, char name[Size])
{
    struct node_t *temp = head->next;
    int flag = 0;
    while (temp != NULL)
    {
        if ((stricmp(temp->town, name)) == 0)
        {
            flag = 1;
            break;
        }
        temp = temp->next;
    }
    return flag;
}
////////////////////////////////////////////////////
// this code is to find town list head for a speciefc district
struct node_t *findTownHead(struct node_d *head, char district[])
{
    struct node_t *townHead;
    struct node_d *temp = head->down;
    while (temp != NULL)
    {
        if (!(stricmp(temp->district, district)))
        {
            townHead = temp->next;
            break;
        }
        temp = temp->down;
    }
    return townHead;
}
// this code will load data from file to my system
void loadDatatoLists(struct node_d *mainHead)
{
    char temp[Size];
    char spletWords[3][Size];
    struct node_d *t;
    struct node_t *newDistrict;
    int pop;
    FILE *file;
    file = fopen("districts.txt", "r");
    while (fgets(temp, Size, file) != NULL)
    {
        char *ptr = strtok(temp, "|");
        int i = 0;
        while (ptr != NULL)
        {
            strcpy(spletWords[i], ptr);
            i++;
            ptr = strtok(NULL, "|");
        }
        pop = atoi(spletWords[2]);
        if ((repeatabilityCheck(mainHead, spletWords[0])) == 1)
        {
            newDistrict = findTownHead(mainHead, spletWords[0]);
            if (repeatabilityCheckforTowns(newDistrict, spletWords[1]) == 0)
            {
                insertTown(pop, spletWords[1], newDistrict);
            }
        }
        else
        {
            t = insertNewDistrict(spletWords[0], mainHead);
            if (repeatabilityCheckforTowns(t->next, spletWords[1]) == 0)
            {
                insertTown(pop, spletWords[1], t->next);
            }
        }
    }
    fclose(file);
}
// this code will calculate the population for town list
int populationCounter(struct node_t *head)
{
    int pop = 0;
    struct node_t *j = head->next;
    while (j != NULL)
    {
        pop = pop + j->population;
        j = j->next;
    }
    return pop;
}
// this code to print the list after sort
void printAfter(struct node_d *mainHead)
{
    struct node_d *t1 = mainHead->down;
    struct node_t *t2;
    while (t1 != NULL)
    {
        t2 = t1->next->next;
        printf("%s,Population = %d:\n", t1->district, populationCounter(t1->next));
        while (t2 != NULL)
        {
            printf("%s ,", t2->town);
            printf("%d", t2->population);
            printf("\n");
            t2 = t2->next;
        }
        printf("----------\n");
        t1 = t1->down;
    }
}
void printBefore(struct node_d *mainHead)
{
    struct node_d *t1 = mainHead->down;
    struct node_t *t2;
    while (t1 != NULL)
    {
        t2 = t1->next->next;
        while (t2 != NULL)
        {
            printf("%s|", t1->district);
            printf("%s|", t2->town);
            printf("%d", t2->population);
            printf("\n");
            t2 = t2->next;
        }
        t1 = t1->down;
    }
}
////////////////////////////////////////////////////
// this all code is to do the radix sort
// this will create an list for char
struct charnode *createcharlist()
{
    struct charnode *head = (struct charnode *)malloc(sizeof(struct charnode));
    if (head == NULL)
    {
        printf("Out of memory");
    }
    head->down = NULL;
    return head;
}
// this will crate a temp list for sort
struct sortnode *createsortlist()
{
    struct sortnode *head = (struct sortnode *)malloc(sizeof(struct sortnode));
    if (head == NULL)
    {
        printf("Out of memory");
    }
    head->next = NULL;
    return head;
}
// this will insert an district to temp
void insertIteamtoSort(char string[], struct sortnode *head, struct node_t *townHead)
{
    struct sortnode *newNode = (struct sortnode *)malloc(sizeof(struct sortnode));
    if (newNode == NULL)
    {
        printf("Out of memory");
        return;
    }
    struct sortnode *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->next = NULL;
    strcpy(newNode->string, string);
    newNode->townList = townHead;
}
// this code will insert an char to list
void insertNewChar(char ch, struct charnode *head)
{
    struct charnode *newChar = (struct charnode *)malloc(sizeof(struct charnode));
    if (newChar == NULL)
    {
        printf("Out of memory");
    }
    struct charnode *temp = head;
    while (temp->down != NULL)
    {
        temp = temp->down;
    }
    temp->down = newChar;
    newChar->down = NULL;
    struct sortnode *sortHead = createsortlist();
    newChar->next = sortHead;
    newChar->letter = ch;
}
// this code will delete the temo sort list permently
void deleteSortlist(struct sortnode *head)
{
    struct sortnode *P, *temp;
    P = head->next;
    free(head);
    while (P != NULL)
    {
        temp = P->next;
        free(P);
        P = temp;
    }
}
// this code will delete all node and just keep the main head of char list
struct charnode *makeSortListsEmpty(struct charnode *mainHead)
{
    struct charnode *P, *temp;
    P = mainHead->down;
    mainHead->down = NULL;
    while (P != NULL)
    {
        temp = P->down;
        free(P->next);
        free(P);
        P = temp;
    }
    return mainHead;
}
// this code will fill the code with all charfrom  A to Z and from a to z and one special char in the first position
void fillListWithChar(struct charnode *head)
{
    for (char i = 'A'; i <= 'Z'; i++)
    {
        insertNewChar(i, head);
    }
    insertNewChar('*', head);
    for (char i = 'a'; i <= 'z'; i++)
    {
        insertNewChar(i, head);
    }
}
// this code will caluclate the district that have the maximum number of digits
int maxDigitNum(struct node_d *head)
{
    int max = strlen(head->down->district);
    for (struct node_d *temp = head->down->down; temp != NULL; temp = temp->down)
    {
        if (strlen(temp->district) > max)
        {
            max = strlen(temp->district);
        }
    }
    return max;
}
// this code will add a special char for all distruct until it digits number reach the maximum(we calculate it in maxDigitNum function)
void starAdder(struct node_d *head, int max)
{
    char stars[Size] = "********************";
    int numOfstar;
    for (struct node_d *temp = head->down; temp != NULL; temp = temp->down)
    {
        numOfstar = max - strlen(temp->district);
        strncat(temp->district, stars, numOfstar);
    }
}
// this code will remove the special char from district name
void starRemover(struct node_d *head)
{
    struct node_d *temp = head->down;
    while (temp != NULL)
    {
        char *ptr = strtok(temp->district, "*");
        strcpy(temp->district, ptr);
        temp = temp->down;
    }
}
// this code will make the radix sort procece
void radixSort(struct node_d *headToSort)
{
    int maxDigits = maxDigitNum(headToSort);
    starAdder(headToSort, maxDigits);
    struct charnode *mainHead = createcharlist();
    fillListWithChar(mainHead);
    for (int digitPos = maxDigits - 1; digitPos >= 0; digitPos--)
    {
        char array[Size];
        for (struct node_d *district = headToSort->down; district != NULL; district = district->down)
        {
            strcpy(array, district->district);
            char ch = array[digitPos];
            if (ch == ' ')
            {
                ch = array[digitPos - 1];
            }
            struct charnode *temp = mainHead->down;
            struct node_t *townHead = district->next;
            while (temp != NULL && temp->letter != ch)
            {
                temp = temp->down;
            }
            if (temp != NULL)
            {
                insertIteamtoSort(array, temp->next, townHead);
            }
        }
        struct node_d *district = headToSort->down;
        for (struct charnode *temp = mainHead->down; temp != NULL; temp = temp->down)
        {
            struct sortnode *temp2 = temp->next->next;
            while (temp2 != NULL)
            {
                strcpy(district->district, temp2->string);
                district->next = temp2->townList;
                temp2 = temp2->next;
                district = district->down;
            }
            deleteSortlist(temp->next);
            temp->next = createsortlist();
        }
    }

    starRemover(headToSort);
    makeSortListsEmpty(mainHead);
    free(mainHead);
}

////////////////////////////////////////////////////
// this code to sort the towns
void townListSorter(struct node_t *head)
{
    struct node_t *i, *j;
    int tempInt;
    char tempString[Size];

    for (i = head->next; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->population > j->population)
            {
                tempInt = i->population;
                i->population = j->population;
                j->population = tempInt;
                strcpy(tempString, i->town);
                strcpy(i->town, j->town);
                strcpy(j->town, tempString);
            }
        }
    }
}
void sortAllTownLists(struct node_d *head)
{
    struct node_d *temp = head->down;
    while (temp != NULL)
    {
        townListSorter(temp->next);
        temp = temp->down;
    }
}
////////////////////////////////////////////////////
// this code will clear the new line that the scanf is keep it in input buffer after we use it and
void clearTrach()
{
    char trach[Size];
    gets(trach);
}
void getter(char string[])
{
    /*
    to remove the warning we can use this way its called regular expression we lern it in java
    but i but it in comment becasue i dont know if it allowable to use it or not
    when use it the code well work without use clearTrach() function and the gets at line 463 ;
    the method is : scanf(" %[^\n]%*c", string);
    other way we can use fgets(string,size,stdin) and remove last char from it because it new line and
    use getchar(); insted of the function that i made (clearTrach);
    // this is othe way i use but its problem int just take two world so if someone enter : Al Amari Camp for example it will not work
    int i = 0;
   char temp [2][Size];
   while(i<2){
    scanf("%s",temp[i]);
    i ++ ;
   }
   strcpy(string,temp[0]);
   strcat(string," ");
   strcat(string,temp[1]);
   }
   */
    // i try those methods and their work but i dont know if it allowable to use it or not so i stay on safe side amd the therd method is not effecient
    gets(string);
    // Remove trailing newline character if present
}
// this code will do opreation number 6
void addDistrictToList(struct node_d *head)
{
    char temp[Size];
    printf("\nPlease enter the name of the district: ");
    getter(temp);
    if (repeatabilityCheck(head, temp) == 0)
    {
        insertNewDistrict(temp, head);
        printf("\n%s has been added to the list\n\n", temp);
    }
    else
    {
        printf("The district you are trying to add is already exists\n\n");
    }
}
// this code will do opereation number 7
void addTowntoCertainDistrict(struct node_d *head)
{
    if (head->down != NULL)
    {
        char temp[Size];
        int pop;
        printf("\nEnter the district you want to add town to it :");
        getter(temp);
        if (repeatabilityCheck(head, temp) == 1)
        {
            struct node_d *P = head->down;
            struct node_t *townHead;
            while (P != NULL)
            {
                if ((stricmp(P->district, temp)) == 0)
                {
                    townHead = P->next;
                    break;
                }
                P = P->down;
            }
            printf("Enter the town name :");
            getter(temp);
            if (repeatabilityCheckforTowns(townHead, temp) == 1)
            {
                printf("The town that you trying to add is already exist\n\n");
            }
            else
            {
                printf("Enter the town population :");
                scanf("%d", &pop);
                insertTown(pop, temp, townHead);
                printf("%s has been added to the list\n\n", temp);
            }
        }
        else
        {
            printf("The district that you entered is not exist in the system\n\n");
        }
    }
    else
    {
        printf("\nTheir are no data on the system\n\n");
    }
}
/////////////////////////////////////////////////////////
// this will do operation number 8
void deletTownfromDistrict(struct node_d *mainHead)
{
    char districtName[Size];
    printf("\nEnter the district name: ");
    getter(districtName);

    if (repeatabilityCheck(mainHead, districtName) == 1)
    {
        struct node_t *townHead = findTownHead(mainHead, districtName);
        if (townHead != NULL)
        {
            char townName[Size];
            printf("Enter the town name: ");
            getter(townName);
            if (repeatabilityCheckforTowns(townHead, townName) == 1)
            {
                struct node_t *P = townHead->next;
                while (P != NULL)
                {
                    if (stricmp(P->town, townName) == 0)
                    {
                        struct node_t *prevTown = P->prev;
                        struct node_t *nextTown = P->next;
                        prevTown->next = nextTown;
                        if (nextTown != NULL)
                            nextTown->prev = prevTown;
                        free(P);
                        printf("%s has been deleted from the district %s\n\n", townName, districtName);
                    }
                    P = P->next;
                }
            }
            else
            {
                printf("The town that you trying to delete is not exist in %s\n\n", districtName);
            }
        }
        else
        {
            printf("No towns found in the district %s\n\n", districtName);
        }
    }
    else
    {
        printf("The district that you entered is not exist in the system\n\n");
    }
}

void deleteTownslist(struct node_t *head)
{
    struct node_t *P, *temp;
    P = head->next;
    free(head);
    while (P != NULL)
    {
        temp = P->next;
        free(P);
        P = temp;
    }
}
/////////////////////////////////////////////////////////
// this will do operation number 9
void deletDistrict(struct node_d *head)
{
    char district[Size];
    printf("\nEnter the district you want to delete: ");
    getter(district);
    if (repeatabilityCheck(head, district) == 1)
    {
        struct node_d *P = head->down;
        while (P != NULL)
        {
            if (stricmp(P->district, district) == 0)
            {
                break;
            }
            P = P->down;
        }
        if (P != NULL)
        {
            struct node_d *up = P->up, *down = P->down;
            up->down = down;
            down->up = up;
            free(P);
            printf("%s is deleted from district list\n\n", district);
        }
        else
        {
            printf("District node not found\n\n");
        }
    }
    else
    {
        printf("The district that you entered does not exist in the system\n\n");
    }
}
// do opereation number 10
void populationCalculation(struct node_d *mainHead)
{
    int max = 0;
    int min = INT_MAX;
    int pop = 0;
    struct node_d *i = mainHead->down;
    while (i != NULL)
    {
        struct node_t *j = i->next->next;
        while (j != NULL)
        {
            if (j->population > max)
            {
                max = j->population;
            }
            if (j->population < min)
            {
                min = j->population;
            }
            pop = pop + j->population;
            j = j->next;
        }
        i = i->down;
    }
    printf("\nThe population of Palestin is : %d", pop);
    printf("\nThe max town population is : %d", max);
    printf("\nThe min town population is : %d\n\n", min);
}
// do opereation number 11
void printDistrictsandPop(struct node_d *mainHead)
{
    struct node_d *i = mainHead->down;
    printf("\n");
    while (i != NULL)
    {
        int pop = 0;
        struct node_t *j = i->next->next;
        while (j != NULL)
        {
            pop = pop + j->population;
            j = j->next;
        }
        printf("%s,Population = %d\n", i->district, pop);
        i = i->down;
    }
    printf("\n");
}
// do opereation number 12
void changeTownPop(struct node_d *mainHead)
{
    char districtName[Size];
    int newPop;
    printf("\nEnter the district name: ");
    getter(districtName);

    if (repeatabilityCheck(mainHead, districtName) == 1)
    {
        struct node_t *townHead = findTownHead(mainHead, districtName);
        if (townHead != NULL)
        {
            char townName[Size];
            printf("Enter the town name: ");
            getter(townName);
            if (repeatabilityCheckforTowns(townHead, townName) == 1)
            {
                printf("Enter the new population : ");
                scanf("%d", &newPop);
                struct node_t *P = townHead->next;
                while (P != NULL)
                {
                    if (stricmp(P->town, townName) == 0)
                    {
                        P->population = newPop;
                        printf("\nthe population has been changed to %d\n\n", newPop);
                        break;
                    }
                    P = P->next;
                }
            }
            else
            {
                printf("The town that you enterd is not exist in %s\n\n", districtName);
            }
        }
        else
        {
            printf("No towns found in the district %s\n\n", districtName);
        }
    }
    else
    {
        printf("The district that you entered is not exist in the system\n\n");
    }
}
// do opereation number 13
void savetoOutputFile(struct node_d *mainHead)
{
    if (mainHead != NULL)
    {
        FILE *file;
        file = fopen("sorted_districts.txt", "w");
        struct node_d *i = mainHead->down;
        while (i != NULL)
        {
            int pop = populationCounter(i->next);
            fprintf(file, "%s District,Population = %d\n", i->district, pop);
            struct node_t *j = i->next->next;
            while (j != NULL)
            {
                fprintf(file, "%s,%d\n", j->town, j->population);
                j = j->next;
            }
            i = i->down;
        }
        fclose(file);
    }
    else
    {
        printf("their is no data in the system");
    }
}

int main()
{
    struct node_d *mainHead = createDistrictList();
    struct node_d *mainHead_sorted = createDistrictList();
    int op;
    while (op != 14)
    {
        printf("\n[-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0{Main Menu}0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-]\n\n");
        printf("1. Load the input file (Palestinian districts and their town with population).\n2. Print the loaded information before sorting (as in the input file format).\n3. Sort the districts alphabetically using Radix sort.\n4. Sort the towns for each district based on population in ascending order.\n5. Print the sorted information.\n6. Add a new district to the list of sorted districts (and sort the list)\n7. Add a new town to a certain district.\n8. Delete a town from a specific district.\n9. Delete a complete district; here, you must delete all towns belonging to that district before deleting it.\n10. Calculate the population of Palestine, the max and min town population.\n11. Print the districts and their total population (without towns details).\n12. Change the population of a town, after prompting the user to enter the district name.\n13. Save to output file.\n14. Exit\n");
        printf("\n[-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-0-]\n\n");
        printf("\nSelect an operation : ");
        scanf("%d", &op);
        clearTrach();
        switch (op)
        {
        case 1:
            loadDatatoLists(mainHead);
            loadDatatoLists(mainHead_sorted);
            printf("\nThe data has been loaded into the system successfully\n\n");
            break;
        case 2:
            printf("\n");
            printBefore(mainHead);
            break;
        case 3:
            radixSort(mainHead_sorted);
            printf("\nThe districts is now sorted using Radix Sort\n\n");
            break;
        case 4:
            sortAllTownLists(mainHead_sorted);
            printf("\nThe towns is now sorted\n\n");
            break;
        case 5:
            printAfter(mainHead_sorted);
            break;
        case 6:
            addDistrictToList(mainHead_sorted);
            radixSort(mainHead_sorted);
            break;
        case 7:
            addTowntoCertainDistrict(mainHead_sorted);
            break;
        case 8:
            deletTownfromDistrict(mainHead_sorted);
            break;
        case 9:
            deletDistrict(mainHead_sorted);
            break;
        case 10:
            populationCalculation(mainHead_sorted);
            break;
        case 11:
            printDistrictsandPop(mainHead_sorted);
            break;
        case 12:
            changeTownPop(mainHead_sorted);
            break;
        case 13:
            savetoOutputFile(mainHead_sorted);
            printf("\nThe data has been saved to the outputfile\n\n");
            break;
        case 14:
            printf("\nThanks for using my program \nGoodBye");
            break;
        default:
            printf("\nPlease try again !!\n\n");
            break;
        }
    }
    return 0;
}