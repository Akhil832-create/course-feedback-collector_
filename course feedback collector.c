#include <stdio.h>
#include <string.h>

struct Feedback
{
    char courseName[100];
    int ratings[5];
};

// Function declarations
void addFeedback();
void viewFeedback();
void searchFeedback();

// FUNCTION 1: ADD FEEDBACK
void addFeedback()
{
    struct Feedback f;
    FILE *fp;
    int i;

    printf("\nEnter Course Name: ");
    scanf(" %99[^\n]", f.courseName);

    printf("\nEnter Ratings (1 to 5)\n");
    printf("1. Course Content: ");
    scanf("%d", &f.ratings[0]);

    printf("2. Teaching Quality: ");
    scanf("%d", &f.ratings[1]);

    printf("3. Course Pace: ");
    scanf("%d", &f.ratings[2]);

    printf("4. Learning Materials: ");
    scanf("%d", &f.ratings[3]);

    printf("5. Overall Satisfaction: ");
    scanf("%d", &f.ratings[4]);

    // Check whether all ratings are valid
    for(i = 0; i < 5; i++)
    {
        if(f.ratings[i] < 1 || f.ratings[i] > 5)
        {
            printf("\nInvalid Rating! Enter ratings between 1 and 5.\n");
            return;
        }
    }

    fp = fopen("feedback.txt", "a");

    if(fp == NULL)
    {
        printf("File cannot be opened!");
        return;
    }

    fprintf(fp, "%s|%d|%d|%d|%d|%d\n",
            f.courseName, f.ratings[0], f.ratings[1],
            f.ratings[2], f.ratings[3], f.ratings[4]);

    fclose(fp);

    printf("\nFeedback Added Successfully!\n");
}


// FUNCTION 2: VIEW ALL FEEDBACK
void viewFeedback()
{
    struct Feedback f;
    FILE *fp;
    int count = 0;

    fp = fopen("feedback.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Feedback Available!\n");
        return;
    }

    printf("\n========== ALL FEEDBACK ==========\n");

    while(fscanf(fp, " %99[^|]|%d|%d|%d|%d|%d",
                 f.courseName, &f.ratings[0], &f.ratings[1],
                 &f.ratings[2], &f.ratings[3], &f.ratings[4]) == 6)
    {
        count++;

        printf("\nFeedback %d\n", count);
        printf("Course Name: %s\n", f.courseName);
        printf("Course Content: %d/5\n", f.ratings[0]);
        printf("Teaching Quality: %d/5\n", f.ratings[1]);
        printf("Course Pace: %d/5\n", f.ratings[2]);
        printf("Learning Materials: %d/5\n", f.ratings[3]);
        printf("Overall Satisfaction: %d/5\n", f.ratings[4]);
    }

    if(count == 0)
        printf("\nNo Feedback Available!\n");

    fclose(fp);
}


// FUNCTION 3: SEARCH FEEDBACK
void searchFeedback()
{
    struct Feedback f;
    FILE *fp;
    char searchName[100];
    int found = 0;

    fp = fopen("feedback.txt", "r");

    if(fp == NULL)
    {
        printf("\nNo Feedback Available!\n");
        return;
    }

    printf("\nEnter Course Name to Search: ");
    scanf(" %99[^\n]", searchName);

    while(fscanf(fp, " %99[^|]|%d|%d|%d|%d|%d",
                 f.courseName, &f.ratings[0], &f.ratings[1],
                 &f.ratings[2], &f.ratings[3], &f.ratings[4]) == 6)
    {
        if(strcmp(f.courseName, searchName) == 0)
        {
            printf("\nFeedback Found!\n");

            printf("\nCourse Name: %s\n", f.courseName);
            printf("Course Content: %d/5\n", f.ratings[0]);
            printf("Teaching Quality: %d/5\n", f.ratings[1]);
            printf("Course Pace: %d/5\n", f.ratings[2]);
            printf("Learning Materials: %d/5\n", f.ratings[3]);
            printf("Overall Satisfaction: %d/5\n", f.ratings[4]);

            found = 1;
        }
    }

    if(found == 0)
        printf("\nCourse Not Found!\n");

    fclose(fp);
}


// MAIN FUNCTION
int main()
{
    int choice;

    do
    {
        printf("\n\n================================");
        printf("\n     COURSE FEEDBACK COLLECTOR");
        printf("\n================================");
        printf("\n1. Add Feedback");
        printf("\n2. View All Feedback");
        printf("\n3. Search Feedback");
        printf("\n4. Exit");

        printf("\n\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                addFeedback();
                break;

            case 2:
                viewFeedback();
                break;

            case 3:
                searchFeedback();
                break;

            case 4:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while(choice != 4);

    return 0;
}
