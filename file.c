// Create task (heap memory)
Task* createTask(int id, char* title, char* deadline) {
    Task* newTask = (Task*)malloc(sizeof(Task));
    newTask->id = id;
    strcpy(newTask->title, title);
    strcpy(newTask->deadline, deadline);
    newTask->status = 0;
    newTask->next = NULL;
    return newTask;
}

// Enqueue
void enqueue(Queue* q, Task* newTask) {
    if (q->rear == NULL) {
        q->front = q->rear = newTask;
        return;
    }
    q->rear->next = newTask;
    q->rear = newTask;
}

// Display tasks
void displayTasks(Queue* q) {
    Task* temp = q->front;
    if (!temp) {
        printf("No tasks.\n");
        return;
    }

    while (temp) {
        printf("ID: %d | Title: %s | Deadline: %s | Status: %s\n",
               temp->id,
               temp->title,
               temp->deadline,
               temp->status ? "Done" : "Pending");
        temp = temp->next;
    }
}

// Delete task
void deleteTask(Queue* q, int id) {
    Task* temp = q->front;
    Task* prev = NULL;

    while (temp) {
        if (temp->id == id) {
            if (prev == NULL) {
                q->front = temp->next;
            } else {
                prev->next = temp->next;
            }

            if (temp == q->rear) {
                q->rear = prev;
            }

            free(temp);
            printf("Task deleted.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Task not found.\n");
}

// Mark complete
void markComplete(Queue* q, int id) {
    Task* temp = q->front;

    while (temp) {
        if (temp->id == id) {
            temp->status = 1;
            printf("Task marked as completed.\n");
            return;
        }
        temp = temp->next;
    }

    printf("Task not found.\n");
}

// Save to file (safe format with '|')
void saveToFile(Queue* q) {
    FILE* f = fopen(FILE_NAME, "w");
    Task* temp = q->front;

    while (temp) {
        fprintf(f, "%d|%s|%s|%d\n",
                temp->id,
                temp->title,
                temp->deadline,
                temp->status);
        temp = temp->next;
    }

    fclose(f);
    printf("Saved to file.\n");
}

// Load from file
int loadFromFile(Queue* q) {
    FILE* f = fopen(FILE_NAME, "r");
    if (!f) return 1;

    int id, status, maxID = 0;
    char title[MAX_TITLE], deadline[50];

    while (fscanf(f, "%d|%[^|]|%[^|]|%d\n",
                  &id, title, deadline, &status) != EOF) {

        Task* t = createTask(id, title, deadline);
        t->status = status;
        enqueue(q, t);

        if (id > maxID) maxID = id;
    }

    fclose(f);
    return maxID + 1;
}

// Free all memory
void freeQueue(Queue* q) {
    Task* temp;
    while (q->front) {
        temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
}
