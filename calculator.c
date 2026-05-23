#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define HISTORY_SIZE 20
#define PI 3.14159265358979323846

typedef struct {
    char expression[100];
    double result;
} HistoryEntry;

HistoryEntry history[HISTORY_SIZE];
int hist_count = 0;
double memory  = 0.0;

void addHistory(const char *expr, double result) {
    if (hist_count < HISTORY_SIZE) {
        strncpy(history[hist_count].expression, expr, 99);
        history[hist_count].result = result;
        hist_count++;
    }
}

void showHistory() {
    if (hist_count == 0) { printf("No history yet.\n"); return; }
    printf("\n=== Calculation History ===\n");
    for (int i = 0; i < hist_count; i++)
        printf("%2d. %-30s = %.6g\n", i+1, history[i].expression, history[i].result);
}

void showMenu() {
    printf("\n========================================\n");
    printf("       Scientific Calculator\n");
    printf("         By: Rupesh Dubey\n");
    printf("========================================\n");
    printf(" BASIC  : +  -  *  /  %%  ^(power)\n");
    printf(" TRIG   : sin cos tan asin acos atan\n");
    printf(" LOG    : log  ln  exp\n");
    printf(" OTHER  : sqrt  abs  ceil  floor\n");
    printf(" MEMORY : MS(store) MR(recall) MC\n");
    printf(" UTIL   : history  clear  exit\n");
    printf("========================================\n");
}

int main() {
    double a, b, result;
    char op[20], expr[100];

    showMenu();

    while (1) {
        printf("\n> Enter operation (e.g. 5 + 3, sqrt 25, sin 90): ");
        scanf("%s", op);

        if (strcmp(op,"exit")==0||strcmp(op,"quit")==0) break;
        if (strcmp(op,"history")==0) { showHistory(); continue; }
        if (strcmp(op,"clear")==0)   { system("clear"); showMenu(); hist_count=0; continue; }
        if (strcmp(op,"MR")==0) { printf("Memory = %.6g\n", memory); continue; }
        if (strcmp(op,"MC")==0) { memory=0; printf("Memory cleared.\n"); continue; }

        if (!strcmp(op,"sqrt")||!strcmp(op,"sin")||!strcmp(op,"cos")||!strcmp(op,"tan")||
            !strcmp(op,"log")||!strcmp(op,"ln")||!strcmp(op,"exp")||!strcmp(op,"abs")||
            !strcmp(op,"ceil")||!strcmp(op,"floor")||!strcmp(op,"asin")||
            !strcmp(op,"acos")||!strcmp(op,"atan")||!strcmp(op,"MS")) {
            scanf("%lf", &a);
            if      (!strcmp(op,"sqrt"))  result = (a<0)?(printf("Error: sqrt of negative\n"),0.0):sqrt(a);
            else if (!strcmp(op,"sin"))   result = sin(a*PI/180.0);
            else if (!strcmp(op,"cos"))   result = cos(a*PI/180.0);
            else if (!strcmp(op,"tan"))   result = tan(a*PI/180.0);
            else if (!strcmp(op,"asin"))  result = asin(a)*180.0/PI;
            else if (!strcmp(op,"acos"))  result = acos(a)*180.0/PI;
            else if (!strcmp(op,"atan"))  result = atan(a)*180.0/PI;
            else if (!strcmp(op,"log"))   result = (a<=0)?(printf("Error\n"),0.0):log10(a);
            else if (!strcmp(op,"ln"))    result = (a<=0)?(printf("Error\n"),0.0):log(a);
            else if (!strcmp(op,"exp"))   result = exp(a);
            else if (!strcmp(op,"abs"))   result = fabs(a);
            else if (!strcmp(op,"ceil"))  result = ceil(a);
            else if (!strcmp(op,"floor")) result = floor(a);
            else { memory=a; printf("Stored %.6g to memory.\n",a); continue; }
            snprintf(expr,sizeof(expr),"%s(%.4g)",op,a);
            printf("  = %.6g\n", result);
            addHistory(expr, result);
            continue;
        }

        scanf("%lf",&a); scanf("%s",op); scanf("%lf",&b);
        if      (!strcmp(op,"+")) result=a+b;
        else if (!strcmp(op,"-")) result=a-b;
        else if (!strcmp(op,"*")) result=a*b;
        else if (!strcmp(op,"/")) { if(b==0){printf("Division by zero!\n");continue;} result=a/b; }
        else if (!strcmp(op,"%")) result=fmod(a,b);
        else if (!strcmp(op,"^")) result=pow(a,b);
        else { printf("Unknown operator\n"); continue; }

        snprintf(expr,sizeof(expr),"%.4g %s %.4g",a,op,b);
        printf("  = %.6g\n", result);
        addHistory(expr, result);
    }
    printf("\nBye! Total calculations: %d\n", hist_count);
    return 0;
}