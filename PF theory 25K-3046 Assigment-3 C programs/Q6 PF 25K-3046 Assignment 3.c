#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4
#define NAME_LEN 100
#define BATCH_LEN 20
#define TYPE_LEN 10
#define DATE_LEN 11
#define INTEREST_LEN 10
#define FILENAME "members.dat"

typedef struct {
    int studentID;
    char fullName[NAME_LEN];
    char batch[BATCH_LEN];
    char membership[TYPE_LEN];
    char regDate[DATE_LEN];
    char dob[DATE_LEN];
    char interest[INTEREST_LEN];
} Student;

Student *students = NULL;
int studentCount = 0;
int capacity = 0;

void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return;
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    int count = size / sizeof(Student);
    if (count == 0) { fclose(fp); return; }
    students = (Student*)malloc(count * sizeof(Student));
    if (!students) { perror("Memory error"); fclose(fp); exit(1); }
    studentCount = fread(students, sizeof(Student), count, fp);
    capacity = count;
    fclose(fp);
}
void saveDatabase() {
    FILE *fp = fopen(FILENAME, "wb");
    if (!fp) { perror("File write error"); return; }
    fwrite(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

int findStudentIndex(int id) {
    int j;
    for (j = 0; j < studentCount; j++)
        if (students[j].studentID == id) return j;
    return -1;
}

void addStudent() {
    Student s;
    printf("ID: "); scanf("%d", &s.studentID); getchar();
    if (findStudentIndex(s.studentID) != -1) { printf("ID exists.\n"); return; }
    printf("Name: "); fgets(s.fullName, NAME_LEN, stdin); s.fullName[strcspn(s.fullName,"\n")]=0;
    printf("Batch: "); fgets(s.batch, BATCH_LEN, stdin); s.batch[strcspn(s.batch,"\n")]=0;
    printf("Membership: "); fgets(s.membership, TYPE_LEN, stdin); s.membership[strcspn(s.membership,"\n")]=0;
    printf("Reg Date: "); fgets(s.regDate, DATE_LEN, stdin); s.regDate[strcspn(s.regDate,"\n")]=0;
    printf("DOB: "); fgets(s.dob, DATE_LEN, stdin); s.dob[strcspn(s.dob,"\n")]=0;
    printf("Interest: "); fgets(s.interest, INTEREST_LEN, stdin); s.interest[strcspn(s.interest,"\n")]=0;

    if (studentCount >= capacity) {
        int newCap = capacity == 0 ? INITIAL_CAPACITY : capacity*2;
        Student *temp = (Student*)realloc(students, newCap * sizeof(Student));
        if (!temp) { perror("Memory error"); exit(1); }
        students = temp; capacity = newCap;
    }
    students[studentCount++] = s;
    saveDatabase();
    printf("Added.\n");
}

void updateStudent() {
    int id; printf("ID to update: "); scanf("%d",&id); getchar();
    int idx = findStudentIndex(id);
    if (idx==-1) { printf("Not found.\n"); return; }
    printf("New Batch: "); fgets(students[idx].batch,BATCH_LEN,stdin); students[idx].batch[strcspn(students[idx].batch,"\n")]=0;
    printf("New Membership: "); fgets(students[idx].membership,TYPE_LEN,stdin); students[idx].membership[strcspn(students[idx].membership,"\n")]=0;
    saveDatabase(); printf("Updated.\n");
}
void deleteStudent() {
    int id; printf("ID to delete: "); scanf("%d",&id); getchar();
    int idx = findStudentIndex(id);
    if (idx==-1) { printf("Not found.\n"); return; }
    int j; for (j=idx; j<studentCount-1; j++) students[j]=students[j+1];
    studentCount--; saveDatabase(); printf("Deleted.\n");
}
void printAllStudents() {
    if (studentCount==0){printf("No records.\n"); return;}
    int j;
    for (j=0;j<studentCount;j++)
        printf("%d | %s | %s | %s | %s | %s | %s\n",
            students[j].studentID,
            students[j].fullName,
            students[j].batch,
            students[j].membership,
            students[j].regDate,
            students[j].dob,
            students[j].interest);
}

void batchReport() {
    char b[BATCH_LEN], t[TYPE_LEN]; printf("Batch: "); fgets(b,BATCH_LEN,stdin); b[strcspn(b,"\n")]=0;
    printf("Interest: "); fgets(t,TYPE_LEN,stdin); t[strcspn(t,"\n")]=0;
    int j, found=0;
    for (j=0;j<studentCount;j++)
        if (strcmp(students[j].batch,b)==0 && strcmp(students[j].interest,t)==0) {
            printf("%d | %s | %s | %s | %s | %s | %s\n",
                students[j].studentID,
                students[j].fullName,
                students[j].batch,
                students[j].membership,
                students[j].regDate,
                students[j].dob,
                students[j].interest);
            found=1;
        }
    if (!found) printf("No matching students.\n");
}

int main() {
    loadDatabase(FILENAME);
    int choice;
    while (1) {
        printf("\n1.Register 2.Update 3.Delete 4.View All 5.Batch Report 6.Exit\nChoice: ");
        if (scanf("%d",&choice)!=1) break; getchar();
        switch(choice){
            case 1:addStudent();break;
            case 2:updateStudent();break;
            case 3:deleteStudent();break;
            case 4:printAllStudents();break;
            case 5:batchReport();break;
            case 6: free(students); exit(0);
            default: printf("Invalid.\n");
        }
    }
    free(students); return 0;
}

