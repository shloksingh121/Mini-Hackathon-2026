#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define LINE_SIZE 256
#define MAX 100
#define SUBJECTS 5
#define PASS_MARK 35
#define GRACE_LIMIT 5.0f
#define UPES_MIN_SGPA 5.0f

typedef struct
{
    int roll_number;
    char name[100];
    float marks[SUBJECTS];
    float total;
    float percentage;
    float sgpa;
    int backlogs;
    char grade[3];
    char status[5];
} student_details;

typedef student_details students[MAX];

char subjects[SUBJECTS][30] = {"AEM I", "Physics", "Programming in C", "Problem Solving", "Environmental Studies"};
int credits[SUBJECTS] = {4, 5, 5, 3, 2}; /* Total = 19 Credits */
students list;
int count = 0;

void saveToFile()
{
    FILE *fp = fopen("students.txt", "w");
    int i, j;
    if(fp == NULL)
    {
        printf("Could not save file\n");
        return;
    }
    fprintf(fp, "%d\n", count);
    for(i = 0; i < count; i++)
    {
        fprintf(fp, "%d\n%s\n", list[i].roll_number, list[i].name);
        for(j = 0; j < SUBJECTS; j++)
        {
            fprintf(fp, "%.2f ", list[i].marks[j]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int readInt(int min, int max)
{
    char buffer[LINE_SIZE], extra;
    int value, c;
    while(1)
    {
        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            if(count > 0) saveToFile();
            exit(0);
        }
        if(strchr(buffer, '\n') == NULL)
        {
            while((c = getchar()) != '\n' && c != EOF);
            printf("Input too long. Enter a number between %d and %d: ", min, max);
            continue;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if(strlen(buffer) <= 10 && sscanf(buffer, "%d %c", &value, &extra) == 1)
        {
            if(value >= min && value <= max)
            {
                return value;
            }
        }
        printf("Enter a number between %d and %d: ", min, max);
    }
}

float readMark()
{
    char buffer[LINE_SIZE], extra;
    float value;
    int c;
    while(1)
    {
        if(fgets(buffer, sizeof(buffer), stdin) == NULL)
        {
            if(count > 0) saveToFile();
            exit(0);
        }
        if(strchr(buffer, '\n') == NULL)
        {
            while((c = getchar()) != '\n' && c != EOF);
            printf("Input too long. Enter marks between 0 and 100: ");
            continue;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if(strlen(buffer) <= 20 && sscanf(buffer, "%f %c", &value, &extra) == 1)
        {
            if(!isnan(value) && !isinf(value) && value >= 0.0f && value <= 100.0f)
            {
                return value;
            }
        }
        printf("Enter marks between 0 and 100: ");
    }
}

int validName(char line[])
{
    int i, hasAlpha = 0;
    size_t len = strlen(line);
    if(len == 0 || len >= 100)
    {
        return 0;
    }
    for(i = 0; line[i] != '\0'; i++)
    {
        if(isalpha((unsigned char)line[i]))
        {
            hasAlpha = 1;
        }
        else if(line[i] != ' ' && line[i] != '.' && line[i] != '-' && line[i] != '\'')
        {
            return 0;
        }
    }
    if(line[0] == '-' || line[0] == '.')
    {
        return 0;
    }
    return hasAlpha;
}

void normalizeSpaces(char str[])
{
    int i = 0, j = 0;
    while(str[i] == ' ' || str[i] == '\t')
    {
        i++;
    }
    for(; str[i] != '\0'; i++)
    {
        if(str[i] == '\t')
        {
            str[i] = ' ';
        }
        if(str[i] == ' ' && (j == 0 || str[j - 1] == ' '))
        {
            continue;
        }
        str[j++] = str[i];
    }
    if(j > 0 && str[j - 1] == ' ')
    {
        j--;
    }
    str[j] = '\0';
}

void readName(char name[], int size)
{
    int c;
    while(1)
    {
        if(fgets(name, size, stdin) == NULL)
        {
            if(count > 0) saveToFile();
            exit(0);
        }
        if(strchr(name, '\n') == NULL)
        {
            while((c = getchar()) != '\n' && c != EOF);
            printf("Name too long (max %d characters). Enter again: ", size - 1);
            continue;
        }
        name[strcspn(name, "\r\n")] = '\0';
        normalizeSpaces(name);
        if(validName(name))
        {
            return;
        }
        printf("Invalid name (use letters, spaces, '.', '-' only). Enter again: ");
    }
}

/* Official UPES UG 10-Point Grade Point Mapping (Handbook Sec 17.1) */
int getSubjectGradePoint(float mark)
{
    if(mark < PASS_MARK) return 0;
    if(mark >= 85) return 10;
    if(mark >= 75) return 9;
    if(mark >= 65) return 8;
    if(mark >= 55) return 7;
    if(mark >= 45) return 6;
    if(mark >= 40) return 5;
    return 4;
}

/* Official UPES UG Letter Grade Mapping */
const char* getSubjectGrade(float mark)
{
    if(mark < PASS_MARK) return "F";
    if(mark >= 85) return "O";
    if(mark >= 75) return "A+";
    if(mark >= 65) return "A";
    if(mark >= 55) return "B+";
    if(mark >= 45) return "B";
    if(mark >= 40) return "C+";
    return "C";
}

void calculateResult(int i)
{
    int j, creditSum = 0, totalCredits = 0;
    list[i].total = 0;
    list[i].backlogs = 0;
    for(j = 0; j < SUBJECTS; j++)
    {
        list[i].total += list[i].marks[j];
        if(list[i].marks[j] < PASS_MARK)
        {
            list[i].backlogs++;
        }
        creditSum += credits[j] * getSubjectGradePoint(list[i].marks[j]);
        totalCredits += credits[j];
    }
    list[i].percentage = list[i].total / SUBJECTS;
    list[i].sgpa = (float)creditSum / totalCredits;
    if(list[i].backlogs > 0)
    {
        strcpy(list[i].grade, "F");
        strcpy(list[i].status, "FAIL");
    }
    else
    {
        if(list[i].percentage >= 85) strcpy(list[i].grade, "O");
        else if(list[i].percentage >= 75) strcpy(list[i].grade, "A+");
        else if(list[i].percentage >= 65) strcpy(list[i].grade, "A");
        else if(list[i].percentage >= 55) strcpy(list[i].grade, "B+");
        else if(list[i].percentage >= 45) strcpy(list[i].grade, "B");
        else if(list[i].percentage >= 40) strcpy(list[i].grade, "C+");
        else strcpy(list[i].grade, "C");
        strcpy(list[i].status, "PASS");
    }
}

int readLine(FILE *fp, char line[], int size)
{
    int c;
    if(fgets(line, size, fp) == NULL)
    {
        return 0;
    }
    if((int)strlen(line) == size - 1 && line[size - 2] != '\n')
    {
        while((c = fgetc(fp)) != '\n' && c != EOF);
        line[strcspn(line, "\r\n")] = '\0';
        return -1;
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

int parseRoll(char line[])
{
    int value;
    char extra;
    if(strlen(line) > 9)
    {
        return 0;
    }
    if(sscanf(line, "%d %c", &value, &extra) != 1)
    {
        return 0;
    }
    if(value < 1 || value > 999999999)
    {
        return 0;
    }
    return value;
}

int parseMarks(char line[], float marks[])
{
    char extra;
    int j;
    if(strlen(line) > 100)
    {
        return 0;
    }
    if(sscanf(line, "%f %f %f %f %f %c", &marks[0], &marks[1], &marks[2], &marks[3], &marks[4], &extra) != 5)
    {
        return 0;
    }
    for(j = 0; j < SUBJECTS; j++)
    {
        if(isnan(marks[j]) || isinf(marks[j]) || !(marks[j] >= 0.0f && marks[j] <= 100.0f))
        {
            return 0;
        }
    }
    return 1;
}

int findStudent(int roll)
{
    int i;
    for(i = 0; i < count; i++)
    {
        if(list[i].roll_number == roll)
        {
            return i;
        }
    }
    return -1;
}

void loadFromFile()
{
    FILE *fp = fopen("students.txt", "r");
    char rollLine[LINE_SIZE], nameLine[LINE_SIZE], marksLine[LINE_SIZE], cleanName[LINE_SIZE], extra;
    student_details temp;
    int n = 0, headerOk, problems = 0, inBadStretch = 0, roll, blank;
    int first, rollRead, nameRead, marksRead;
    if(fp == NULL)
    {
        return;
    }
    first = readLine(fp, rollLine, LINE_SIZE);
    if(first == 0)
    {
        fclose(fp);
        return;
    }
    headerOk = first == 1 && strlen(rollLine) <= 9 && sscanf(rollLine, "%d %c", &n, &extra) == 1 && n >= 0 && n <= MAX;
    if(headerOk)
    {
        rollRead = readLine(fp, rollLine, LINE_SIZE);
    }
    else
    {
        rollRead = first;
        problems = 1;
        inBadStretch = 1;
    }
    nameRead = readLine(fp, nameLine, LINE_SIZE);
    marksRead = readLine(fp, marksLine, LINE_SIZE);
    while(rollRead != 0)
    {
        blank = rollRead == 1 && strspn(rollLine, " \t") == strlen(rollLine);
        if(count >= MAX && !blank)
        {
            problems++;
            break;
        }
        roll = 0;
        if(rollRead == 1 && !blank)
        {
            roll = parseRoll(rollLine);
        }
        strcpy(cleanName, nameLine);
        normalizeSpaces(cleanName);
        if(roll != 0 && nameRead == 1 && marksRead == 1 && validName(cleanName) && parseMarks(marksLine, temp.marks) && findStudent(roll) == -1)
        {
            temp.roll_number = roll;
            strcpy(temp.name, cleanName);
            list[count] = temp;
            calculateResult(count);
            count++;
            inBadStretch = 0;
            rollRead = readLine(fp, rollLine, LINE_SIZE);
            nameRead = readLine(fp, nameLine, LINE_SIZE);
            marksRead = readLine(fp, marksLine, LINE_SIZE);
        }
        else
        {
            if(!blank && !inBadStretch)
            {
                problems++;
                inBadStretch = 1;
            }
            strcpy(rollLine, nameLine);
            rollRead = nameRead;
            strcpy(nameLine, marksLine);
            nameRead = marksRead;
            marksRead = readLine(fp, marksLine, LINE_SIZE);
        }
    }
    fclose(fp);
    if(headerOk && n != count && problems == 0)
    {
        problems++;
    }
    if(problems > 0)
    {
        remove("students_backup.txt");
        if(rename("students.txt", "students_backup.txt") == 0)
        {
            saveToFile();
            printf("Warning: %d problem(s) found in students.txt.\n", problems);
            printf("Valid students were loaded. Original file saved as students_backup.txt\n");
        }
        else
        {
            printf("Warning: %d problem(s) found in students.txt.\n", problems);
            printf("Valid students were loaded. Could not make a backup, so the file was left as it is.\n");
        }
    }
}

void addStudent()
{
    int j, roll;
    if(count >= MAX)
    {
        printf("List is full\n");
        return;
    }
    printf("Enter roll number (1 - 999999999): ");
    roll = readInt(1, 999999999);
    if(findStudent(roll) != -1)
    {
        printf("Roll number already exists\n");
        return;
    }
    list[count].roll_number = roll;
    printf("Enter name: ");
    readName(list[count].name, 100);
    for(j = 0; j < SUBJECTS; j++)
    {
        printf("Enter marks in %s (%d Credits): ", subjects[j], credits[j]);
        list[count].marks[j] = readMark();
    }
    calculateResult(count);
    count++;
    saveToFile();
    printf("Student added successfully\n");
}

void viewAll()
{
    int i;
    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    printf("\n+------------+----------------------+----------+--------+----------+-------+--------+\n");
    printf("| %-10s | %-20s | %-8s | %-6s | %-8s | %-5s | %-6s |\n", "Roll", "Name", "Percent", "SGPA", "Backlogs", "Grade", "Status");
    printf("+------------+----------------------+----------+--------+----------+-------+--------+\n");
    for(i = 0; i < count; i++)
    {
        printf("| %-10d | %-20.20s | %-8.2f | %-6.2f | %-8d | %-5s | %-6s |\n",
               list[i].roll_number, list[i].name, list[i].percentage, list[i].sgpa,
               list[i].backlogs, list[i].grade, list[i].status);
    }
    printf("+------------+----------------------+----------+--------+----------+-------+--------+\n\n");
}

void loadSampleData()
{
    char names[10][30] = {"Mihit Sharma", "Shlok Singh", "Ankush Das", "Koshika Bansal", "Rohit Singh", "Mohit Singh", "Somit Singh", "Purohit Singh", "Sumohit Singh", "Divyanshu Bisht"};
    int rolls[10] = {101, 102, 103, 104, 105, 106, 107, 108, 109, 110};
    float marks[10][SUBJECTS] = {
        {95, 90, 100, 100, 100},
        {78, 82, 75, 80, 85},
        {65, 70, 60, 72, 68},
        {88, 91, 84, 93, 90},
        {45, 50, 42, 55, 48},
        {35, 35, 35, 35, 32},
        {92, 95, 30, 90, 94},
        {82, 78, 80, 76, 84},
        {50, 28, 60, 30, 55},
        {96, 94, 98, 92, 95}
    };
    int i, j, added = 0;
    for(i = 0; i < 10; i++)
    {
        if(count >= MAX)
        {
            break;
        }
        if(findStudent(rolls[i]) != -1)
        {
            continue;
        }
        list[count].roll_number = rolls[i];
        strcpy(list[count].name, names[i]);
        for(j = 0; j < SUBJECTS; j++)
        {
            list[count].marks[j] = marks[i][j];
        }
        calculateResult(count);
        count++;
        added++;
    }
    saveToFile();
    printf("%d sample students added\n", added);
}

void printMarksheet(int i)
{
    int j, totalCredits = 0, earnedCreditPoints = 0, gp;
    printf("\n+----------------------------------------------------------------------+\n");
    printf("|                      UPES UNIVERSITY MARKSHEET                       |\n");
    printf("+----------------------------------------------------------------------+\n");
    printf("| Roll Number : %-54d |\n", list[i].roll_number);
    printf("| Name        : %-54.54s |\n", list[i].name);
    printf("+---------------------------+---------+--------+-------+----+----------+\n");
    printf("| Subject                   | Credits | Marks  | Grade | GP | Remark   |\n");
    printf("+---------------------------+---------+--------+-------+----+----------+\n");
    for(j = 0; j < SUBJECTS; j++)
    {
        gp = getSubjectGradePoint(list[i].marks[j]);
        totalCredits += credits[j];
        earnedCreditPoints += credits[j] * gp;
        printf("| %-25s | %-7d | %-6.2f | %-5s | %-2d | %-8s |\n",
               subjects[j],
               credits[j],
               list[i].marks[j],
               getSubjectGrade(list[i].marks[j]),
               gp,
               (list[i].marks[j] < PASS_MARK) ? "BACKLOG" : "PASS");
    }
    printf("+---------------------------+---------+--------+-------+----+----------+\n");
    printf("| Total Marks: %6.2f / %-3d | Percentage : %6.2f%%     | SGPA : %-6.2f |\n",
           list[i].total, SUBJECTS * 100, list[i].percentage, list[i].sgpa);
    printf("| Credit Pts : %3d / %-6d | Overall Grd: %-11s | Status: %-5s |\n",
           earnedCreditPoints, totalCredits * 10, list[i].grade, list[i].status);
    if(list[i].backlogs == 0 && list[i].sgpa < UPES_MIN_SGPA)
    {
        printf("| UPES Note  : SGPA < 5.00 (Min UG Criteria Not Met - Improvement Req) |\n");
    }
    printf("+----------------------------------------------------------------------+\n\n");
}

int containsCaseInsensitive(const char *haystack, const char *needle)
{
    char h[100], n[100];
    int i;
    for(i = 0; haystack[i] != '\0' && i < 99; i++)
    {
        h[i] = (char)tolower((unsigned char)haystack[i]);
    }
    h[i] = '\0';
    for(i = 0; needle[i] != '\0' && i < 99; i++)
    {
        n[i] = (char)tolower((unsigned char)needle[i]);
    }
    n[i] = '\0';
    return strstr(h, n) != NULL;
}

void searchStudent()
{
    int mode, roll, i, matches = 0;
    char query[100];
    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    printf("Search by:\n1.Roll Number\n2.Name (Partial/Full)\n0.Cancel\nChoice: ");
    mode = readInt(0, 2);
    if(mode == 0)
    {
        return;
    }
    if(mode == 1)
    {
        printf("Enter roll number to search: ");
        roll = readInt(1, 999999999);
        i = findStudent(roll);
        if(i == -1)
        {
            printf("Student not found\n");
            return;
        }
        printMarksheet(i);
    }
    else
    {
        printf("Enter name or part of name to search: ");
        readName(query, sizeof(query));
        for(i = 0; i < count; i++)
        {
            if(containsCaseInsensitive(list[i].name, query))
            {
                printMarksheet(i);
                matches++;
            }
        }
        if(matches == 0)
        {
            printf("No matching students found for \"%s\"\n", query);
        }
        else
        {
            printf("Found %d matching student(s)\n\n", matches);
        }
    }
}

void showRankList()
{
    student_details copy[MAX], temp;
    int i, j, rank = 1, firstFailed, secondFailed;
    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    for(i = 0; i < count; i++)
    {
        copy[i] = list[i];
    }
    for(i = 0; i < count - 1; i++)
    {
        for(j = 0; j < count - 1 - i; j++)
        {
            firstFailed = copy[j].backlogs > 0;
            secondFailed = copy[j + 1].backlogs > 0;
            if(firstFailed > secondFailed ||
               (firstFailed == secondFailed && copy[j].total < copy[j + 1].total - 0.005f) ||
               (firstFailed == secondFailed && fabs(copy[j].total - copy[j + 1].total) <= 0.005f && copy[j].backlogs > copy[j + 1].backlogs) ||
               (firstFailed == secondFailed && fabs(copy[j].total - copy[j + 1].total) <= 0.005f && copy[j].backlogs == copy[j + 1].backlogs && copy[j].roll_number > copy[j + 1].roll_number))
            {
                temp = copy[j];
                copy[j] = copy[j + 1];
                copy[j + 1] = temp;
            }
        }
    }
    printf("\n+--------+------------+----------------------+----------+----------+--------+----------+--------+\n");
    printf("| %-6s | %-10s | %-20s | %-8s | %-8s | %-6s | %-8s | %-6s |\n", "Rank", "Roll", "Name", "Total", "Percent", "SGPA", "Backlogs", "Status");
    printf("+--------+------------+----------------------+----------+----------+--------+----------+--------+\n");
    for(i = 0; i < count; i++)
    {
        if(i > 0 && (fabs(copy[i].total - copy[i - 1].total) > 0.005f || (copy[i].backlogs > 0) != (copy[i - 1].backlogs > 0)))
        {
            rank = i + 1;
        }
        printf("| %-6d | %-10d | %-20.20s | %-8.2f | %-8.2f | %-6.2f | %-8d | %-6s |\n",
               rank, copy[i].roll_number, copy[i].name, copy[i].total,
               copy[i].percentage, copy[i].sgpa, copy[i].backlogs, copy[i].status);
    }
    printf("+--------+------------+----------------------+----------+----------+--------+----------+--------+\n\n");
}

void showStatistics()
{
    int i, j, passed = 0, failed = 0, top = -1, totalBacklogs = 0, subjectFails, graceEligible = 0, failedSubjIndex, firstTopperIdx, tieCount;
    float classTotal = 0, sgpaTotal = 0, sum, maxSubjectMark;
    char topperDisplay[40];

    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    for(i = 0; i < count; i++)
    {
        classTotal += list[i].percentage;
        sgpaTotal += list[i].sgpa;
        totalBacklogs += list[i].backlogs;
        if(strcmp(list[i].status, "PASS") == 0)
        {
            passed++;
            if(top == -1 || list[i].total > list[top].total)
            {
                top = i;
            }
        }
        else
        {
            failed++;
        }
    }
    printf("\n================ CLASS STATISTICS ================\n");
    printf("Total students           : %d\n", count);
    printf("Passed                   : %d\n", passed);
    printf("Failed                   : %d\n", failed);
    printf("Total backlogs in class  : %d\n", totalBacklogs);
    printf("Pass percentage          : %.2f%%\n", passed * 100.0 / count);
    printf("Class average percentage : %.2f%%\n", classTotal / count);
    printf("Class average UPES SGPA  : %.2f / 10.00\n", sgpaTotal / count);
    if(top != -1)
    {
        printf("Overall topper (Passed)  : ");
        for(i = 0; i < count; i++)
        {
            if(list[i].backlogs == 0 && fabs(list[i].total - list[top].total) <= 0.005f)
            {
                printf("%s (Roll %d) ", list[i].name, list[i].roll_number);
            }
        }
        printf("- %.2f / %d (SGPA: %.2f)\n\n", list[top].total, SUBJECTS * 100, list[top].sgpa);
    }
    else
    {
        printf("Overall topper (Passed)  : None (No student passed all subjects)\n\n");
    }

    printf("+---------------------------+---------+----------+----------------------+----------+--------+\n");
    printf("| %-25s | %-7s | %-8s | %-20s | %-8s | %-6s |\n", "Subject", "Credits", "Average", "Topper", "Marks", "Failed");
    printf("+---------------------------+---------+----------+----------------------+----------+--------+\n");
    for(j = 0; j < SUBJECTS; j++)
    {
        sum = 0;
        maxSubjectMark = -1.0f;
        subjectFails = 0;
        for(i = 0; i < count; i++)
        {
            sum += list[i].marks[j];
            if(list[i].marks[j] > maxSubjectMark)
            {
                maxSubjectMark = list[i].marks[j];
            }
            if(list[i].marks[j] < PASS_MARK)
            {
                subjectFails++;
            }
        }
        firstTopperIdx = 0;
        tieCount = 0;
        for(i = 0; i < count; i++)
        {
            if(fabs(list[i].marks[j] - maxSubjectMark) <= 0.005f)
            {
                if(tieCount == 0)
                {
                    firstTopperIdx = i;
                }
                tieCount++;
            }
        }
        if(tieCount > 1)
        {
            snprintf(topperDisplay, sizeof(topperDisplay), "%.14s (+%d)", list[firstTopperIdx].name, tieCount - 1);
        }
        else
        {
            snprintf(topperDisplay, sizeof(topperDisplay), "%.20s", list[firstTopperIdx].name);
        }
        printf("| %-25s | %-7d | %-8.2f | %-20.20s | %-8.2f | %-6d |\n",
               subjects[j], credits[j], sum / count, topperDisplay, maxSubjectMark, subjectFails);
    }
    printf("+---------------------------+---------+----------+----------------------+----------+--------+\n\n");

    printf("Grace Marks Advisory (1 Backlog, needs <= %.0f marks to pass):\n", GRACE_LIMIT);
    for(i = 0; i < count; i++)
    {
        if(list[i].backlogs == 1)
        {
            failedSubjIndex = -1;
            for(j = 0; j < SUBJECTS; j++)
            {
                if(list[i].marks[j] < PASS_MARK)
                {
                    failedSubjIndex = j;
                    break;
                }
            }
            if(failedSubjIndex != -1 && (PASS_MARK - list[i].marks[failedSubjIndex]) <= GRACE_LIMIT)
            {
                printf("  -> %s (Roll %d): %.2f in %s (Needs +%.2f grace marks to PASS)\n",
                       list[i].name, list[i].roll_number,
                       list[i].marks[failedSubjIndex], subjects[failedSubjIndex],
                       PASS_MARK - list[i].marks[failedSubjIndex]);
                graceEligible++;
            }
        }
    }
    if(graceEligible == 0)
    {
        printf("  None eligible.\n");
    }
    printf("==================================================\n\n");
}

void editStudent()
{
    int i, j, roll, newRoll, choice, subject;
    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    printf("Enter roll number to edit: ");
    roll = readInt(1, 999999999);
    i = findStudent(roll);
    if(i == -1)
    {
        printf("Student not found\n");
        return;
    }
    printf("Editing %s (Roll %d)\n", list[i].name, list[i].roll_number);
    printf("1.Change name\n2.Change marks of one subject\n3.Change all subject marks\n4.Change roll number\n0.Cancel\nChoice: ");
    choice = readInt(0, 4);
    if(choice == 1)
    {
        printf("Enter new name: ");
        readName(list[i].name, 100);
    }
    else if(choice == 2)
    {
        for(j = 0; j < SUBJECTS; j++)
        {
            printf("%d.%s (%d Credits, Current: %.2f)\n", j + 1, subjects[j], credits[j], list[i].marks[j]);
        }
        printf("Choose subject: ");
        subject = readInt(1, SUBJECTS);
        printf("Enter new marks in %s: ", subjects[subject - 1]);
        list[i].marks[subject - 1] = readMark();
    }
    else if(choice == 3)
    {
        for(j = 0; j < SUBJECTS; j++)
        {
            printf("Enter new marks in %s (%d Credits, Current: %.2f): ", subjects[j], credits[j], list[i].marks[j]);
            list[i].marks[j] = readMark();
        }
    }
    else if(choice == 4)
    {
        printf("Enter new roll number: ");
        newRoll = readInt(1, 999999999);
        if(newRoll != list[i].roll_number && findStudent(newRoll) != -1)
        {
            printf("Roll number already exists\n");
            return;
        }
        list[i].roll_number = newRoll;
    }
    else
    {
        return;
    }
    calculateResult(i);
    saveToFile();
    printf("Student updated\n");
}

void deleteStudent()
{
    int i, roll, confirm;
    if(count == 0)
    {
        printf("No students yet\n");
        return;
    }
    printf("Enter roll number to delete: ");
    roll = readInt(1, 999999999);
    i = findStudent(roll);
    if(i == -1)
    {
        printf("Student not found\n");
        return;
    }
    printf("Delete %s? Enter 1 to confirm, 0 to cancel: ", list[i].name);
    confirm = readInt(0, 1);
    if(confirm == 0)
    {
        printf("Cancelled\n");
        return;
    }
    for(; i < count - 1; i++)
    {
        list[i] = list[i + 1];
    }
    count--;
    saveToFile();
    printf("Student deleted\n");
}

void exportReport()
{
    FILE *fp;
    int i, j, k;
    if(count == 0)
    {
        printf("No students to export\n");
        return;
    }
    fp = fopen("report.csv", "w");
    if(fp == NULL)
    {
        printf("Could not create report.csv. If it is open in Excel, close it and try again\n");
        return;
    }
    fprintf(fp, "Roll,Name");
    for(j = 0; j < SUBJECTS; j++)
    {
        fprintf(fp, ",%s (%d Cr)", subjects[j], credits[j]);
    }
    fprintf(fp, ",Total,Percentage,SGPA,Backlogs,Grade,Status\n");
    for(i = 0; i < count; i++)
    {
        fprintf(fp, "%d,\"", list[i].roll_number);
        for(k = 0; list[i].name[k] != '\0'; k++)
        {
            if(list[i].name[k] == '"')
            {
                fputc('"', fp);
            }
            fputc(list[i].name[k], fp);
        }
        fputc('"', fp);
        for(j = 0; j < SUBJECTS; j++)
        {
            fprintf(fp, ",%.2f", list[i].marks[j]);
        }
        fprintf(fp, ",%.2f,%.2f,%.2f,%d,%s,%s\n", list[i].total, list[i].percentage, list[i].sgpa, list[i].backlogs, list[i].grade, list[i].status);
    }
    fclose(fp);
    printf("Report saved as report.csv (%d students)\n", count);
}

int main()
{
    int choice;
    loadFromFile();
    do
    {
        printf("    MENU\n\n");
        printf("1.Add\n2.View All\n3.Search\n4.Rank List\n5.Statistics\n6.Edit\n7.Delete\n8.Load Sample Data\n9.Export Report\n0.Exit\nChoice: ");
        choice = readInt(0, 9);
        switch(choice)
        {
            case 0:
                if(count > 0)
                {
                    saveToFile();
                }
                printf("Program Exited\n");
                break;
            case 1:
                addStudent();
                break;
            case 2:
                viewAll();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                showRankList();
                break;
            case 5:
                showStatistics();
                break;
            case 6:
                editStudent();
                break;
            case 7:
                deleteStudent();
                break;
            case 8:
                loadSampleData();
                break;
            case 9:
                exportReport();
                break;
            default:
                printf("Invalid choice\n");
                break;
        }
    } while(choice != 0);
    return 0;
}
