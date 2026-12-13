/* 
University Exam Timetable and Resource Scheduler
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_ENROLLMENTS 500
#define MAX_TIMESLOTS 50
#define MAX_COURSES 7
#define MAX_ROOMS 5
#define MAX_ALLOCATIONS 200
#define STUDENT_FILE "data/students.txt"
#define ENROLLMENT_FILE "data/enrollments.txt"
#define TIMESLOT_FILE "data/timeslots.txt"
#define TIMETABLE_FILE "data/timetable.txt"
#define ALLOCATION_FILE "data/allocations.txt"

typedef struct { 
    int id; 
    char name[60]; 
} Student;

typedef struct { 
    int id; 
    char code[16], name[50]; 
    int enrolled, degree; 
} Course;

typedef struct { 
    int studentID, courseID; 
} Enrollment;

typedef struct { 
    int id; 
    char date[20], start[16], end[16]; 
} TimeSlot;

typedef struct { 
    int id; 
    char name[24]; 
    int capacity; 
} Room;

typedef struct { 
    int courseID, slotID, roomID, seats; 
} Allocation;

Student students[MAX_STUDENTS];
Enrollment enrollments[MAX_ENROLLMENTS];
TimeSlot slots[MAX_TIMESLOTS];
Allocation allocations[MAX_ALLOCATIONS];

Course courses[MAX_COURSES] = {
    {1,"CSE103","Structured Programming",0,0},
    {2,"CSE205","Data Structures",0,0},
    {3,"CSE207","Algorithms",0,0},
    {4,"CSE211","Computer Architecture",0,0},
    {5,"MAT201","Differential Equation",0,0},
    {6,"GED103","Functional Bengali",0,0},
    {7,"MAT101","Calculus",0,0}
};
Room rooms[MAX_ROOMS] = {
    {1,"K103",30},
    {2,"K104",36},
    {3,"K105",40},
    {4,"K106",35},
    {5,"K108",25}
};

int ns, ne, nt, na, graph[MAX_COURSES][MAX_COURSES], examSlot[MAX_COURSES], scheduleOK;
int inputEnded;

/* Input and lookup helpers */
void getLine(const char *msg, char *s, int size) {
    int ch;

    printf("%s", msg);

    if (!fgets(s, size, stdin)) {
        s[0] = '\0';
        inputEnded = 1;
        return;
    }

    if (strchr(s, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of an overlong input line. */
        }
    }

    s[strcspn(s, "\n")] = '\0';
}

int getInt(const char *msg) {
    char s[80], *end;
    long n;

    for (;;) {
        getLine(msg, s, sizeof(s));

        if (inputEnded) {
            return -1;
        }

        n = strtol(s, &end, 10);

        while (*end == ' ' || *end == '\t') {
            end++;
        }

        if (s[0] && !*end && n >= -2147483647L - 1 && n <= 2147483647L) {
            return (int)n;
        }

        printf("Please enter a valid number.\n");
    }
}

int studentIndex(int id) {
    int i; 
    for (i=0;i<ns;i++) 
        if (students[i].id==id) 
        return i;
    return -1;
}

int courseIndex(int id) {
    int i; 
    for (i=0;i<MAX_COURSES;i++) 
        if (courses[i].id==id) 
        return i;
    return -1;
}

int slotIndex(int id) {
    int i; 
    for (i=0;i<nt;i++) 
        if (slots[i].id==id) 
            return i;
    return -1;
}

int roomIndex(int id) {
    int i; 
    for (i=0;i<MAX_ROOMS;i++) 
        if (rooms[i].id==id) 
            return i;
    return -1;
}

/* File handling */
void saveStudents(void) {
    FILE *f=fopen(STUDENT_FILE,"w"); 
    int i; 
    if(!f) 
        return;

    for(i=0;i<ns;i++) 
        fprintf(f,"%d|%s\n",students[i].id,students[i].name);
    fclose(f);
}

void saveEnrollments(void) {
    FILE *f=fopen(ENROLLMENT_FILE,"w"); 
    int i; 
    if(!f) 
        return;
    
    for(i=0;i<ne;i++) 
        fprintf(f,"%d|%d\n",enrollments[i].studentID,enrollments[i].courseID);
    fclose(f);
}

void saveSlots(void) {
    FILE *f=fopen(TIMESLOT_FILE,"w"); 
    int i; 
    if(!f) 
        return;
    
    for(i=0;i<nt;i++) 
        fprintf(f,"%d|%s|%s|%s\n",slots[i].id,slots[i].date,slots[i].start,slots[i].end);
    fclose(f);
}

void saveSchedule(void) {
    FILE *f=fopen(TIMETABLE_FILE,"w"); 
    int i; 
    if(!f) 
        return;

    if(scheduleOK) 
        for(i=0;i<MAX_COURSES;i++) 
            fprintf(f,"%d|%d\n",courses[i].id,examSlot[i]);
    fclose(f);
}

void saveAllocations(void) {
    FILE *f=fopen(ALLOCATION_FILE,"w"); 
    int i; 
    if(!f) 
        return;
    
    for(i=0;i<na;i++) 
        fprintf(f,"%d|%d|%d|%d\n",allocations[i].courseID, allocations[i].slotID,allocations[i].roomID,allocations[i].seats);
    fclose(f);
}

void loadData(void) {
    FILE *f;
    char s[160], name[60], date[20], start[16], end[16];
    int a, b, c, d, i, course, duplicate;
    int timetableSeen[MAX_COURSES] = {0};

    f = fopen(STUDENT_FILE, "r");
    if (f) {
        while (ns < MAX_STUDENTS && fgets(s, sizeof(s), f)) {
            if (sscanf(s, "%d|%59[^\n]", &a, name) == 2 &&
                a > 0 && studentIndex(a) < 0) {
                students[ns].id = a;
                strcpy(students[ns].name, name);
                ns++;
            }
        }
        fclose(f);
    }

    f = fopen(ENROLLMENT_FILE, "r");
    if (f) {
        while (ne < MAX_ENROLLMENTS && fgets(s, sizeof(s), f)) {
            if (sscanf(s, "%d|%d", &a, &b) == 2 &&
                studentIndex(a) >= 0 && courseIndex(b) >= 0) {
                duplicate = 0;

                for (i = 0; i < ne; i++) {
                    if (enrollments[i].studentID == a &&
                        enrollments[i].courseID == b) {
                        duplicate = 1;
                        break;
                    }
                }

                if (!duplicate) {
                    enrollments[ne++] = (Enrollment){a, b};
                }
            }
        }
        fclose(f);
    }

    f = fopen(TIMESLOT_FILE, "r");
    if (f) {
        while (nt < MAX_TIMESLOTS && fgets(s, sizeof(s), f)) {
            if (sscanf(s, "%d|%19[^|]|%15[^|]|%15[^\n]",
                       &a, date, start, end) == 4 &&
                a > 0 && slotIndex(a) < 0) {
                slots[nt].id = a;
                strcpy(slots[nt].date, date);
                strcpy(slots[nt].start, start);
                strcpy(slots[nt].end, end);
                nt++;
            }
        }
        fclose(f);
    }

    for (i = 0; i < MAX_COURSES; i++) {
        examSlot[i] = -1;
    }

    f = fopen(TIMETABLE_FILE, "r");
    if (f) {
        while (fgets(s, sizeof(s), f)) {
            if (sscanf(s, "%d|%d", &a, &b) == 2) {
                course = courseIndex(a);

                if (course >= 0 && slotIndex(b) >= 0 &&
                    !timetableSeen[course]) {
                    examSlot[course] = b;
                    timetableSeen[course] = 1;
                }
            }
        }
        fclose(f);
    }

    scheduleOK = 1;
    for (i = 0; i < MAX_COURSES; i++) {
        if (!timetableSeen[i]) {
            scheduleOK = 0;
            break;
        }
    }

    f = fopen(ALLOCATION_FILE, "r");
    if (f) {
        while (na < MAX_ALLOCATIONS && fgets(s, sizeof(s), f)) {
            if (sscanf(s, "%d|%d|%d|%d", &a, &b, &c, &d) == 4 &&
                courseIndex(a) >= 0 && slotIndex(b) >= 0 &&
                roomIndex(c) >= 0 && d > 0) {
                allocations[na++] = (Allocation){a, b, c, d};
            }
        }
        fclose(f);
    }
}

void invalidate(void) {
    int i; 
    scheduleOK=0; 
    na=0;
    for(i=0;i<MAX_COURSES;i++) 
        examSlot[i]=-1;
    saveSchedule(); 
    saveAllocations();
}

/* Student management */
void showStudents(void) {
    int i; 
    printf("\n--- STUDENT LIST ---\n");
    if(!ns) 
        printf("No students found.\n");
    for(i=0;i<ns;i++) 
        printf("%d  %s\n",students[i].id,students[i].name);
}

void addStudent(void) {
    Student s;
    if(ns==MAX_STUDENTS) { 
        printf("Student list is full.\n"); 
        return; 
    }

    s.id=getInt("Student ID: ");
    if(s.id<=0 || studentIndex(s.id)>=0) { 
        printf("Invalid or duplicate ID.\n"); 
        return; 
    }

    getLine("Student name: ",s.name,sizeof(s.name));

    if(!s.name[0] || strchr(s.name,'|')) { 
        printf("Invalid name.\n"); 
        return; 
    }
    students[ns++]=s; 
    saveStudents(); 
    printf("Student saved.\n");
}

/* Sub menu: Student Management */
void studentMenu(void) {
    int c;
    do {
        printf("\n========== STUDENT MANAGEMENT ==========\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Main Menu\n");
        c=getInt("Choice: ");
        if(c==1) 
            addStudent(); 
        else if(c==2) 
            showStudents();
        else if(c!=3) 
            printf("Invalid choice.\n");
    } while(c != 3 && c >= 0);
}

/* Enrollment management */
void showCourses(void) {
    int i; 
    printf("\n--- PREDEFINED COURSES ---\n");
    for(i=0;i<MAX_COURSES;i++) 
        printf("%d  %-10s %s\n",courses[i].id,courses[i].code,courses[i].name);
}

void showEnrollments(void) {
    int i,s,c; 
    printf("\n--- ENROLLMENT LIST ---\n");
    if(!ne) 
        printf("No enrollments found.\n");
    for(i=0;i<ne;i++) {
        s=studentIndex(enrollments[i].studentID); 
        c=courseIndex(enrollments[i].courseID);
        if(s>=0 && c>=0) 
            printf("%d %-18s %-10s %s\n",students[s].id,students[s].name, courses[c].code,courses[c].name);
    }
}

void addEnrollment(void) {
    int sid,cid,i;
    if(!ns) { 
        printf("Add a student first.\n"); 
        return; 
    }

    if(ne==MAX_ENROLLMENTS) { 
        printf("Enrollment list is full.\n"); 
        return; 
    }

    showStudents(); 
    sid=getInt("Student ID: ");

    if(studentIndex(sid)<0) { 
        printf("Student not found.\n"); 
        return; 
    }

    showCourses(); 
    cid=getInt("Course ID: ");

    if(courseIndex(cid)<0) { 
        printf("Course not found.\n"); 
        return; 
    }
    for(i=0;i<ne;i++) 
        if(enrollments[i].studentID==sid && enrollments[i].courseID==cid) {
            printf("Already enrolled.\n"); 
            return;
    }

    enrollments[ne++]=(Enrollment){sid,cid};
    saveEnrollments(); 
    invalidate(); 
    printf("Enrollment saved. Regenerate the timetable.\n");
}

/* Sub menu: Enrollments */
void enrollmentMenu(void) {
    int c;
    do {
        printf("\n========== ENROLLMENT MANAGEMENT ==========\n");
        printf("1. Enroll Students to a Course\n");
        printf("2. Display Enrollments\n");
        printf("3. Main Menu\n");
        c=getInt("Choice: ");

        if(c==1) 
            addEnrollment(); 
        else if(c==2) 
            showEnrollments();
        else if(c!=3) 
            printf("Invalid choice.\n");
    } while(c != 3 && c >= 0);
}

/* Time-slot management */
void showSlots(void) {
    int i; 
    printf("\n--- AVAILABLE TIME SLOTS ---\n");
    if(!nt) 
    printf("No time slots found.\n");

    for(i=0;i<nt;i++) 
        printf("%d  %s  %s-%s\n",slots[i].id,slots[i].date,slots[i].start,slots[i].end);
}

void addSlot(void) {
    TimeSlot t;
    if(nt==MAX_TIMESLOTS) { 
        printf("Time-slot list is full.\n"); 
        return; 
    }
    t.id=getInt("Slot ID: ");

    if(t.id<=0 || slotIndex(t.id)>=0) { 
        printf("Invalid or duplicate slot ID.\n"); 
        return; 
    }

    getLine("Date (YYYY-MM-DD): ",t.date,sizeof(t.date));
    getLine("Start time: ",t.start,sizeof(t.start));
    getLine("End time: ",t.end,sizeof(t.end));
    
    if(!t.date[0] || !t.start[0] || !t.end[0] || strchr(t.date,'|') || strchr(t.start,'|') || strchr(t.end,'|')) {
        printf("Invalid slot details.\n"); 
        return;
    }

    slots[nt++]=t; 
    saveSlots(); 
    invalidate(); 
    printf("Slot saved. Regenerate the timetable.\n");
}

/* Sub menu: Times Slots */
void timeSlotMenu(void) {
    int c;
    do {
        printf("\n========== TIME SLOT MANAGEMENT ==========\n");
        printf("1. Add a Time Slot\n");
        printf("2. Display Time Slots\n");
        printf("3. Main Menu\n");
        c=getInt("Choice: ");

        if(c==1) 
            addSlot(); 
        else if(c==2) 
            showSlots();
        else if(c!=3) 
            printf("Invalid choice.\n");
    } while(c != 3 && c >= 0);
}

/* Conflict graph, Quick Sort and scheduling */
void buildGraph(void) {
    int i,j,a,b;
    memset(graph,0,sizeof(graph));

    for(i=0;i<MAX_COURSES;i++) courses[i].enrolled=courses[i].degree=0;
    for(i=0;i<ne;i++) {
        a=courseIndex(enrollments[i].courseID);
        if(a>=0) courses[a].enrolled++;
        for(j=i+1;j<ne;j++) if(enrollments[i].studentID==enrollments[j].studentID) {
            b=courseIndex(enrollments[j].courseID);
            if(a>=0 && b>=0 && a!=b) graph[a][b]=graph[b][a]=1;
        }
    }

    for(i=0;i<MAX_COURSES;i++) for(j=0;j<MAX_COURSES;j++) courses[i].degree+=graph[i][j];
}
int priority(int a,int b) {
    if(courses[a].degree!=courses[b].degree) return courses[a].degree>courses[b].degree;
    if(courses[a].enrolled!=courses[b].enrolled) return courses[a].enrolled>courses[b].enrolled;
    return courses[a].id<courses[b].id;
}

int partition(int a[],int low,int high) {
    int p=a[high],i=low-1,j,t;

    for(j=low;j<high;j++) 
        if(priority(a[j],p)) {
        t=a[++i]; a[i]=a[j]; a[j]=t;
    }

    t=a[i+1]; 
    a[i+1]=a[high]; 
    a[high]=t; 
    return i+1;
}

void quickSort(int a[],int low,int high) {
    int p; 
    if(low<high) { 
        p=partition(a,low,high); 
        quickSort(a,low,p-1); 
        quickSort(a,p+1,high); 
    }
}

int validSlot(int course,int slot) {
    int i;
    for(i=0;i<MAX_COURSES;i++) 
        if(graph[course][i] && examSlot[i]==slots[slot].id) 
            return 0;
    
    return 1;
}
int validateLoadedSchedule(void) {
    int i, j, slot;

    for (i = 0; i < MAX_COURSES; i++) {
        slot = slotIndex(examSlot[i]);

        if (slot < 0) {
            return 0;
        }

        for (j = i + 1; j < MAX_COURSES; j++) {
            if (graph[i][j] && examSlot[i] == examSlot[j]) {
                return 0;
            }
        }
    }

    return 1;
}

int backtrack(int pos,int order[]) {
    int s,c; 
    if (pos == MAX_COURSES) {
        return 1;
    }

    c = order[pos];
    for(s=0;s<nt;s++) 
        if(validSlot(c,s)) {
            examSlot[c]=slots[s].id;
            if(backtrack(pos+1,order)) 
                return 1;
            examSlot[c]=-1;
        }

    return 0;
}

void generateTimetable(void) {
    int order[MAX_COURSES],i,s,ok=1;

    if(!nt) { 
        printf("Add time slots first.\n"); 
        return; 
    }

    buildGraph();
    for(i=0;i<MAX_COURSES;i++) { 
        order[i]=i; 
        examSlot[i]=-1; 
    }

    quickSort(order,0,MAX_COURSES-1);

    printf("\nCourse priority (Using Quick Sort):\n");
    for(i=0;i<MAX_COURSES;i++) printf("%s  Conflicts:%d  Enrollments:%d\n",
        courses[order[i]].code,courses[order[i]].degree,courses[order[i]].enrolled);

    /* Try greedy graph coloring first. */
    for(i=0;i<MAX_COURSES;i++) {
        for(s=0;s<nt;s++) 
            if(validSlot(order[i],s)) { 
                examSlot[order[i]]=slots[s].id; 
                break; 
            }

        if(examSlot[order[i]]<0) { 
            ok=0; 
            break; 
        }
    }

    if(!ok) {
        for(i=0;i<MAX_COURSES;i++) examSlot[i]=-1;
        printf("Greedy failed; trying backtracking...\n");
        ok=backtrack(0,order);
    }

    if(!ok) { 
        invalidate(); 
        printf("No valid timetable with the available slots.\n"); 
        return; 
    }
    scheduleOK=1; 
    na=0; 
    saveSchedule(); 
    saveAllocations();
    printf("Timetable generated and saved.\n");
}

void showTimetable(void) {
    int i,j;
    if(!scheduleOK) { 
        printf("Generate a timetable first.\n"); 
        return; 
    }

    printf("\n========== GENERATED EXAM TIMETABLE ==========\n");
    for(i=0;i<nt;i++) {
        printf("\nSlot %d | %s | %s-%s\n",slots[i].id,slots[i].date,slots[i].start,slots[i].end);
        for(j=0;j<MAX_COURSES;j++) 
            if(examSlot[j]==slots[i].id)
                printf("%-10s %-28s Students: %d\n",courses[j].code,courses[j].name,courses[j].enrolled);
    }
}

/* Room allocation */
int roomFree(int id,int slot,Allocation temp[],int count) {
    int i; 
    for(i=0;i<count;i++) 
        if(temp[i].roomID==id && temp[i].slotID==slot) 
            return 0;
    
    return 1;
}

void allocateRooms(void) {
    Allocation temp[MAX_ALLOCATIONS]; 
    int count=0,c,r,best,remaining,seats,used[MAX_ROOMS];

    if(!scheduleOK) { 
        printf("\nGenerate the timetable first.\n"); 
        return; 
    }

    for(c=0;c<MAX_COURSES;c++) {
        remaining=courses[c].enrolled; 
        memset(used,0,sizeof(used));
        
        while(remaining>0) {
            best=-1;
            for (r = 0; r < MAX_ROOMS; r++) {
                if (!used[r] &&
                    roomFree(rooms[r].id, examSlot[c], temp, count) &&
                    (best < 0 || rooms[r].capacity > rooms[best].capacity)) {
                    best = r;
                }
            }

            if (best < 0 || count == MAX_ALLOCATIONS) { 
                    printf("Insufficient room capacity. Allocation not saved.\n"); 
                    return; 
                }

            seats=rooms[best].capacity<remaining?rooms[best].capacity:remaining;
            temp[count++]=(Allocation){
                courses[c].id,examSlot[c],rooms[best].id,seats
            };

            used[best]=1; 
            remaining-=seats;
        }
    }
    memcpy(allocations,temp,count*sizeof(Allocation)); na=count; saveAllocations();
    printf("Room allocation completed and saved.\n");
}

void showAllocations(void) {
    int i,c,r,total[MAX_COURSES]={0};

    if(!na) { 
        printf("No allocations. Allocate rooms first.\n"); 
        return; 
    }

    printf("\n========== ROOM ALLOCATION DETAILS ==========\n");
    printf("Course     Slot   Room           Seats\n");
    for(i=0;i<na;i++) {
        c=courseIndex(allocations[i].courseID); r=roomIndex(allocations[i].roomID);
        if(c>=0 && r>=0) {
            printf("%-10s %-6d %-14s %d/%d\n",courses[c].code,allocations[i].slotID,
                   rooms[r].name,allocations[i].seats,rooms[r].capacity);
            total[c]+=allocations[i].seats;
        }
    }

    printf("\nSeat summary:\n");
    for(i=0;i<MAX_COURSES;i++) 
        printf("%-10s Enrolled:%-3d Allocated:%d\n", courses[i].code,courses[i].enrolled,total[i]);
}

/* Sub menu: Timetable */
void timetableMenu(void) {
    int c;
    do {
        printf("\n======= EXAM TIMETABLE & ROOM ALLOCATION =======\n");
        printf("1. Generate Timetable\n");
        printf("2. Display Timetable\n");
        printf("3. Allocate Rooms\n");
        printf("4. Display Room Allocations\n");
        printf("5. Main Menu\n");

        c = getInt("Enter your choice: ");

        if(c==1) 
            generateTimetable(); 
        else if(c==2) 
            showTimetable();
        else if(c==3) 
            allocateRooms(); 
        else if(c==4) 
            showAllocations();
        else if(c!=5) 
        printf("Invalid choice!\n");
    } while(c != 5 && c >= 0);
}

/* Main menu */
int main(void) {
    int choice;
    loadData(); buildGraph();
    
    do {
        printf("\n================================================\n");
        printf("       UNIVERSITY EXAM TIMETABLE SCHEDULER");
        printf("\n================================================\n");
        printf("1. Student\n");
        printf("2. Enrollment\n");
        printf("3. Time Slots\n");
        printf("4. Exam Timetable and Rooms Allocation\n");
        printf("5. Exit\n");

        choice = getInt("\nEnter your choice: ");

        if(choice==1) 
            studentMenu(); 
        else if(choice==2) 
            enrollmentMenu();
        else if(choice==3) 
            timeSlotMenu(); 
        else if(choice==4) 
            timetableMenu();
        else if(choice==5) 
            printf("Changes saved.\n");
        else printf("Invalid choice!\n");
    } 
    while(choice != 5 && choice >= 0);
    
    return 0;
}