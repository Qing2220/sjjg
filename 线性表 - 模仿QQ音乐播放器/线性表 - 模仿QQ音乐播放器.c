/*
 * 简易音乐播放器 —— 歌曲管理 + 播放列表（队列） + 播放历史（栈）
 *
 * 依据《C版本-音乐播放器实现步骤》文档：
 *   阶段1  项目基础搭建
 *   阶段2  数据结构定义（链表 / 队列 / 栈）
 *   阶段3  链表操作实现（歌曲列表管理）
 *   阶段4  队列操作实现（播放列表）    —— 文档原文
 *   阶段5  栈操作实现（播放历史）      —— 文档未写，按对称结构补全
 *
 * 编译：gcc music_player.c -o music_player
 *   Windows(MinGW)：gcc music_player.c -o music_player.exe
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#endif

/* ==================== 阶段1：项目基础搭建 ==================== */

/* 步骤1.2：需要的头文件
 *   stdio.h  —— printf / fgets
 *   stdlib.h —— malloc / free / atoi
 *   string.h —— strcmp / strcpy / strlen / strcspn
 *   time.h   —— 时间处理
 */

/* 步骤1.3：定义常量 */
#define MAX_NAME_LEN 100    /* 歌曲名最大长度 */
#define MAX_ARTIST_LEN 100  /* 歌手名最大长度 */
#define MAX_ALBUM_LEN 100   /* 专辑名最大长度 */
#define MAX_PATH_LEN 512    /* 音频文件路径最大长度 */

/* ==================== 阶段2：数据结构定义 ==================== */

/* 步骤2.1：定义歌曲信息结构体 */
typedef struct {
    char name[MAX_NAME_LEN];     /* 歌曲名称 */
    char artist[MAX_ARTIST_LEN]; /* 歌手 */
    char album[MAX_ALBUM_LEN];   /* 专辑 */
    char path[MAX_PATH_LEN];     /* 音频文件路径（可选，留空则只做模拟播放） */
} Song;

/* 步骤2.2：定义链表节点结构体（用于存储歌曲列表） */
typedef struct ListNode {
    Song song;             /* 存储歌曲信息 */
    struct ListNode *next; /* 指向下一个节点的指针 */
} ListNode;

/* 步骤2.3：定义队列节点和队列结构体（用于播放队列） */
typedef struct QueueNode {
    Song song;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue {
    QueueNode *front; /* 队头指针 */
    QueueNode *rear;  /* 队尾指针 */
    int size;         /* 队列大小 */
} Queue;

/* 步骤2.4：定义栈节点和栈结构体（用于播放历史，文档未写，按对称结构补全） */
typedef struct StackNode {
    Song song;
    struct StackNode *next;
} StackNode;

typedef struct Stack {
    StackNode *top; /* 栈顶指针 */
    int size;       /* 栈大小 */
} Stack;

/* ==================== 函数声明 ==================== */

void readLine(char *buffer, int size);
void freeSongList(ListNode **head);

/* ==================== 阶段3：链表操作实现（歌曲列表管理） ==================== */

/* 步骤3.1：创建链表节点 */
ListNode *createListNode(Song song) {
    ListNode *node = (ListNode *)malloc(sizeof(ListNode));

    if (node == NULL) {
        printf("内存分配失败！无法创建节点。\n");
        return NULL;
    }

    node->song = song; /* 复制歌曲信息 */
    node->next = NULL; /* 新节点是尾节点 */
    return node;
}

/* 步骤3.2：添加歌曲到链表尾部
 * 二级指针：空链表时需要修改头指针
 */
void addSongToList(ListNode **head, Song song) {
    ListNode *node = createListNode(song);

    if (node == NULL) {
        return; /* 创建失败，直接返回 */
    }

    if (*head == NULL) {
        /* 空链表：新节点直接作为头节点 */
        *head = node;
    } else {
        /* 遍历到链表尾部 */
        ListNode *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = node;
    }

    printf("添加成功：%s —— %s\n", song.name, song.artist);
}

/* 步骤3.3：查找歌曲（按歌曲名） */
ListNode *findSongInList(ListNode *head, const char *name) {
    ListNode *current = head;

    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current; /* 找到匹配歌曲 */
        }
        current = current->next;
    }

    return NULL; /* 未找到 */
}

/* 步骤3.4：删除歌曲（按歌曲名） */
int deleteSongFromList(ListNode **head, const char *name) {
    if (*head == NULL) {
        printf("歌曲列表为空，无法删除！\n");
        return 0;
    }

    ListNode *current = *head;
    ListNode *previous = NULL;

    /* 找到要删除的节点，并记录它的前驱 */
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("未找到歌曲：%s\n", name);
        return 0;
    }

    if (previous == NULL) {
        /* 删除的是头节点：直接把头指针指向下一个节点 */
        *head = current->next;
    } else {
        /* 删除中间/尾节点：让前驱跳过该节点 */
        previous->next = current->next;
    }

    printf("删除成功：%s\n", current->song.name);
    free(current); /* 释放被删除节点的内存 */
    return 1;
}

/* 步骤3.5：显示所有歌曲 */
void displayAllSongs(ListNode *head) {
    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名", "歌手", "专辑");
    printf("--------------------------------------------------------------\n");

    int index = 1;
    ListNode *current = head;

    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("--------------------------------------------------------------\n");
    printf("共 %d 首歌曲\n", index - 1);
}

/* 步骤3.6（可选）：修改歌曲信息 */
int modifySongInList(ListNode *head, const char *name) {
    ListNode *target = findSongInList(head, name);

    if (target == NULL) {
        printf("未找到歌曲：%s\n", name);
        return 0;
    }

    char newName[MAX_NAME_LEN];
    char newArtist[MAX_ARTIST_LEN];
    char newAlbum[MAX_ALBUM_LEN];

    printf("当前信息：%s —— %s —— %s\n",
           target->song.name, target->song.artist, target->song.album);

    printf("请输入新的歌曲名（直接回车保持不变）：");
    readLine(newName, MAX_NAME_LEN);
    if (strlen(newName) > 0) {
        strcpy(target->song.name, newName);
    }

    printf("请输入新的歌手（直接回车保持不变）：");
    readLine(newArtist, MAX_ARTIST_LEN);
    if (strlen(newArtist) > 0) {
        strcpy(target->song.artist, newArtist);
    }

    printf("请输入新的专辑（直接回车保持不变）：");
    readLine(newAlbum, MAX_ALBUM_LEN);
    if (strlen(newAlbum) > 0) {
        strcpy(target->song.album, newAlbum);
    }

    printf("修改成功！\n");
    return 1;
}

/* ==================== 阶段4：队列操作实现（播放列表） ==================== */

/* 步骤4.1：实现队列初始化函数 */
void initQueue(Queue *queue) {
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 步骤4.2：实现入队函数（添加歌曲到播放队列） */
void enqueue(Queue *queue, Song song) {
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));

    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        /* 队列为空，新节点既是队头也是队尾 */
        queue->front = queue->rear = newNode;
    } else {
        /* 队列不为空，将新节点连接到队尾 */
        queue->rear->next = newNode;
        queue->rear = newNode;
    }

    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

/* 步骤4.3：实现出队函数（播放下一首）
 * 成功返回 1，队列为空返回 0；出队的歌曲通过 song 返回
 */
int dequeue(Queue *queue, Song *song) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    QueueNode *temp = queue->front;

    *song = temp->song;        /* 取出队头歌曲 */
    queue->front = temp->next; /* 队头后移 */

    if (queue->front == NULL) {
        /* 删除后链表为空，队尾也要置空 */
        queue->rear = NULL;
    }

    free(temp); /* 释放节点内存 */
    queue->size--;
    return 1;
}

/* 步骤4.4：显示播放队列 */
void displayQueue(Queue *queue) {
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名", "歌手", "专辑");
    printf("--------------------------------------------------------------\n");

    int index = 1;
    QueueNode *current = queue->front;

    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("--------------------------------------------------------------\n");
    printf("队列中共有 %d 首歌曲\n", queue->size);
}

/* 步骤4.5：清空播放队列 */
void clearQueue(Queue *queue) {
    QueueNode *current = queue->front;

    while (current != NULL) {
        QueueNode *next = current->next;
        free(current);
        current = next;
    }

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    printf("播放队列已清空！\n");
}

/* ==================== 阶段5：栈操作实现（播放历史） ==================== */

/* 步骤5.1：实现栈初始化函数 */
void initStack(Stack *stack) {
    stack->top = NULL;
    stack->size = 0;
}

/* 步骤5.2：实现入栈函数（把播放过的歌曲压入历史） */
void push(Stack *stack, Song song) {
    StackNode *newNode = (StackNode *)malloc(sizeof(StackNode));

    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top; /* 新节点指向原栈顶 */
    stack->top = newNode;       /* 新节点成为新栈顶 */
    stack->size++;

    printf("已记录播放历史：%s\n", song.name);
}

/* 步骤5.3：实现出栈函数（删除最近播放的一条历史） */
int pop(Stack *stack, Song *song) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    StackNode *temp = stack->top;

    *song = temp->song;        /* 取出栈顶歌曲 */
    stack->top = temp->next;   /* 栈顶下移 */
    free(temp);                /* 释放节点内存 */
    stack->size--;

    printf("已删除一条播放历史：%s\n", song->name);
    return 1;
}

/* 步骤5.4：显示播放历史 */
void displayStack(Stack *stack) {
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名", "歌手", "专辑");
    printf("--------------------------------------------------------------\n");

    int index = 1;
    StackNode *current = stack->top;

    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }

    printf("--------------------------------------------------------------\n");
    printf("共有 %d 条播放历史\n", stack->size);
}

/* 步骤5.5：清空播放历史 */
void clearStack(Stack *stack) {
    StackNode *current = stack->top;

    while (current != NULL) {
        StackNode *next = current->next;
        free(current);
        current = next;
    }

    stack->top = NULL;
    stack->size = 0;
    printf("播放历史已清空！\n");
}

/* ==================== 辅助函数 ==================== */

/* 播放歌曲：调用系统默认播放器真正播放音频文件
 * Windows → ShellExecuteA；macOS → open；Linux → xdg-open
 * 返回 1 表示已成功调用播放器，返回 0 表示只能做模拟播放
 */
int playSong(const char *path) {
    if (path == NULL || path[0] == '\0') {
        return 0; /* 没有填写路径，只能模拟播放 */
    }

    FILE *fp = fopen(path, "rb");
    if (fp == NULL) {
        printf("未找到音频文件：%s（按模拟播放处理）\n", path);
        return 0;
    }
    fclose(fp);

#ifdef _WIN32
    HINSTANCE result = ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)result <= 32) {
        printf("调用系统播放器失败（错误码 %d）\n", (int)(INT_PTR)result);
        return 0;
    }
#elif defined(__APPLE__)
    char command[1024];
    snprintf(command, sizeof(command), "open \"%s\"", path);
    if (system(command) != 0) {
        printf("调用系统播放器失败：%s\n", path);
        return 0;
    }
#else
    char command[1024];
    snprintf(command, sizeof(command), "xdg-open \"%s\" &", path);
    if (system(command) != 0) {
        printf("调用系统播放器失败：%s\n", path);
        return 0;
    }
#endif

    printf("已调用系统播放器播放：%s\n", path);
    return 1;
}

#ifdef _WIN32
/* Windows 控制台读写统一走 UTF-8，避免中文输入输出乱码 */
static void initConsoleUTF8(void) {
    SetConsoleOutputCP(CP_UTF8); /* 输出按 UTF-8 */
    SetConsoleCP(CP_UTF8);       /* 输入按 UTF-8 */
}

/* 从 Windows 控制台读取一行（宽字符 → UTF-8） */
static int readConsoleLine(char *buffer, int size) {
    wchar_t wide[512];
    DWORD count = 0;
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;

    if (!GetConsoleMode(handle, &mode)) {
        return 0; /* 输入被重定向（管道/文件），交给 fgets 处理 */
    }

    if (!ReadConsoleW(handle, wide, 511, &count, NULL)) {
        return 0;
    }

    wide[count] = L'\0';
    while (count > 0 && (wide[count - 1] == L'\r' || wide[count - 1] == L'\n')) {
        wide[--count] = L'\0';
    }

    if (WideCharToMultiByte(CP_UTF8, 0, wide, -1, buffer, size, NULL, NULL) == 0) {
        buffer[0] = '\0';
    }
    return 1;
}
#endif

/* 读取一行输入（自动去掉行末换行符） */
void readLine(char *buffer, int size) {
#ifdef _WIN32
    if (readConsoleLine(buffer, size)) {
        return; /* Windows 控制台输入（宽字符转 UTF-8） */
    }
#endif

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

/* 释放整条链表（程序退出前调用，避免内存泄漏） */
void freeSongList(ListNode **head) {
    ListNode *current = *head;

    while (current != NULL) {
        ListNode *next = current->next;
        free(current);
        current = next;
    }

    *head = NULL;
}

/* ==================== 主函数：菜单驱动 ==================== */

int main(void) {
#ifdef _WIN32
    /* 让 Windows 控制台按 UTF-8 输出，避免中文乱码 */
    initConsoleUTF8();
#endif

    ListNode *head = NULL; /* 歌曲库：链表 */
    Queue playQueue;       /* 播放列表：队列 */
    Stack historyStack;    /* 播放历史：栈 */

    initQueue(&playQueue);
    initStack(&historyStack);

    Song song;
    char name[MAX_NAME_LEN];
    char choice[32];

    while (1) {
        printf("\n============ 音乐播放器 ============\n");
        printf("-- 歌曲管理（链表） --\n");
        printf("1. 添加歌曲\n");
        printf("2. 删除歌曲\n");
        printf("3. 查找歌曲\n");
        printf("4. 显示所有歌曲\n");
        printf("5. 修改歌曲信息\n");
        printf("-- 播放列表（队列） --\n");
        printf("6. 添加歌曲到播放队列\n");
        printf("7. 播放下一首\n");
        printf("8. 显示播放队列\n");
        printf("9. 清空播放队列\n");
        printf("-- 播放历史（栈） --\n");
        printf("10. 显示播放历史\n");
        printf("11. 删除最近一条播放历史\n");
        printf("12. 清空播放历史\n");
        printf("13. 直接播放歌曲库中的歌曲\n");
        printf("0. 退出程序\n");
        printf("请选择操作：");
        readLine(choice, sizeof(choice));

        switch (atoi(choice)) {
        case 1:
            printf("请输入歌曲名：");
            readLine(song.name, MAX_NAME_LEN);
            printf("请输入歌手：");
            readLine(song.artist, MAX_ARTIST_LEN);
            printf("请输入专辑：");
            readLine(song.album, MAX_ALBUM_LEN);
            printf("请输入音频文件路径（可直接回车，仅做模拟播放）：");
            readLine(song.path, MAX_PATH_LEN);
            addSongToList(&head, song);
            break;

        case 2:
            printf("请输入要删除的歌曲名：");
            readLine(name, MAX_NAME_LEN);
            deleteSongFromList(&head, name);
            break;

        case 3: {
            printf("请输入要查找的歌曲名：");
            readLine(name, MAX_NAME_LEN);
            ListNode *found = findSongInList(head, name);
            if (found != NULL) {
                printf("查找成功：%s —— %s —— %s\n",
                       found->song.name, found->song.artist, found->song.album);
            } else {
                printf("未找到歌曲：%s\n", name);
            }
            break;
        }

        case 4:
            displayAllSongs(head);
            break;

        case 5:
            printf("请输入要修改的歌曲名：");
            readLine(name, MAX_NAME_LEN);
            modifySongInList(head, name);
            break;

        case 6: {
            printf("请输入要加入播放队列的歌曲名：");
            readLine(name, MAX_NAME_LEN);
            ListNode *found = findSongInList(head, name);
            if (found == NULL) {
                printf("歌曲库中没有这首歌：%s\n", name);
            } else {
                enqueue(&playQueue, found->song);
            }
            break;
        }

        case 7: {
            /* 出队播放，并把播放过的歌曲压入历史栈 */
            Song current;
            if (dequeue(&playQueue, &current)) {
                printf("正在播放：%s —— %s\n", current.name, current.artist);
                playSong(current.path); /* 有音频路径就真的出声 */
                push(&historyStack, current);
            }
            break;
        }

        case 8:
            displayQueue(&playQueue);
            break;

        case 9:
            clearQueue(&playQueue);
            break;

        case 10:
            displayStack(&historyStack);
            break;

        case 11: {
            Song removed;
            pop(&historyStack, &removed);
            break;
        }

        case 12:
            clearStack(&historyStack);
            break;

        case 13: {
            /* 直接播放歌曲库中的某首歌（不入队，直接播） */
            printf("请输入要播放的歌曲名：");
            readLine(name, MAX_NAME_LEN);
            ListNode *found = findSongInList(head, name);
            if (found == NULL) {
                printf("歌曲库中没有这首歌：%s\n", name);
            } else {
                printf("正在播放：%s —— %s\n", found->song.name, found->song.artist);
                playSong(found->song.path);
                push(&historyStack, found->song);
            }
            break;
        }

        case 0:
            printf("感谢使用，再见！\n");
            freeSongList(&head);
            clearQueue(&playQueue);
            clearStack(&historyStack);
            return 0;

        default:
            printf("无效的选项，请重新输入！\n");
        }
    }
}
