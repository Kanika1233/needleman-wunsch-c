#include <stdio.h>
#include <string.h>
#define MAX 100
int main(){
    char s1[MAX], s2[MAX];
    char a1[2*MAX], a2[2*MAX];
    int matrix[MAX][MAX];
    int path[MAX][MAX] = {0};
    int i, j, k = 0;
    int match = 1, mismatch = -1, gap = -1;

    printf("Enter first sequence: ");  //Enter first Input sequence
    scanf("%99s", s1);
    printf("Enter second sequence: "); //Enter second Input sequence
    scanf("%99s", s2);

    int m = strlen(s1);
    int n = strlen(s2);

    for(i = 0; i <= m; i++) // Initializing first row 
        matrix[i][0] = i * gap;
    for(j = 0; j <= n; j++)  // Initializing first column
        matrix[0][j] = j * gap;

    for(i = 1; i <= m; i++){  // Filling the scoring matrix
        for(j = 1; j <= n; j++){
            int d, u, l;    //d = diagonal, u = upward, l = leftward
            if(s1[i-1] == s2[j-1])
                d = matrix[i-1][j-1] + match;
            else
                d = matrix[i-1][j-1] + mismatch;

            u = matrix[i-1][j] + gap;      //i and j cannot be the same values, as it will represent the diagonal cell, which is already calculated in the above if-else statement
            l = matrix[i][j-1] + gap;
            
            matrix[i][j] = d; //which value is the largest - upward or leftward, and assign it to the current cell d = any value in cell (after match/mismatch)
            if(u > matrix[i][j]) 
                matrix[i][j] = u;
            if(l > matrix[i][j])
                matrix[i][j] = l;
        }
    }

    i = m; // Tracebacking
    j = n;

    while(i > 0 || j > 0){
        path[i][j] = 1;
        if(i > 0 && j > 0 &&
           matrix[i][j] == matrix[i-1][j-1] +
           (s1[i-1] == s2[j-1] ? match : mismatch)){
            a1[k] = s1[i-1];
            a2[k] = s2[j-1];
            i--;
            j--;
        }
        else if(i > 0 &&
                matrix[i][j] == matrix[i-1][j] + gap)
        {
            a1[k] = s1[i-1];
            a2[k] = '-';
            i--;
        }
        else
        {
            a1[k] = '-';
            a2[k] = s2[j-1];
            j--;
        }
        k++;
    }
    path[0][0] = 1; //tracebacking stops at (0,0) cell, so we mark it as part of the path
 
    printf("\nSCORING MATRIX\n\n"); // Print matrix with sequences

    printf("       ");  // Space for row labels
    printf("  -  |");

    for(j = 0; j < n; j++)
        printf("  %c  |", s2[j]);

    printf("\n");  // Move to the next line after column headings

    for(i = 0; i <= m; i++){
        if(i == 0)
            printf("  -   |");
        else
            printf("  %c   |", s1[i-1]);

        for(j = 0; j <= n; j++){ //Printing the matrix with the traceback path marked with an asterisk
            if(path[i][j])
                printf("%3d* |", matrix[i][j]);
            else
                printf("%3d  |", matrix[i][j]);
        }

        printf("\n");  // Move to the next line after each complete matrix row
    }

    a1[k] = '\0';     // Reversing the aligned sequences
    a2[k] = '\0';

    for(i = 0; i < k/2; i++){ //Swapping the first half with the second half of alignment
        char temp;
        temp = a1[i];
        a1[i] = a1[k-1-i];
        a1[k-1-i] = temp;

        temp = a2[i];
        a2[i] = a2[k-1-i];
        a2[k-1-i] = temp;
    }

    printf("\nOPTIMAL ALIGNMENT\n");  // Printing alignment
    printf("%s\n", a1);
    printf("%s\n", a2);
    printf("\nOptimal Score = %d\n", matrix[m][n]);
    printf("\n* = Traceback path\n");
    printf("Match = +1, Mismatch = -1, Gap = -1\n");
}
