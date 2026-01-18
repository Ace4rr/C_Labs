#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    double data;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    Node *head;
    int size;
} List;

void init_list(List *lst) {
    lst->head=NULL;
    lst->size=0;
}

Node* get_node_at(List *lst, int pos) {
    if (pos < 1 || pos > lst->size) return NULL;
    Node *cur=lst->head;
    for (int i=1; i < pos; i++)
        cur=cur->next;
    return cur;
}
void insert_at(List *lst, int pos, double value) {
    if (pos < 1 || pos > lst->size + 1) {
        printf("Position error\n");
        return;
    }
    Node *n=(Node*)malloc(sizeof(Node));
    n->data=value;
    if (lst->size == 0) {
        n->next=n->prev=n;
        lst->head=n;
    } else if (pos == 1) {
        Node *tail=lst->head->prev;
        n->next=lst->head;
        n->prev=tail;
        tail->next=n;
        lst->head->prev=n;
        lst->head=n;
    } else {
        Node *cur=get_node_at(lst, pos - 1);
        n->next=cur->next;
        n->prev=cur;
        cur->next->prev=n;
        cur->next=n;
    }
    lst->size++;
}

void delete_at(List *lst, int pos) {
    if (lst->size == 0 || pos < 1 || pos > lst->size) {
        printf("Detetion error\n");
        return;
    }

    Node *v=get_node_at(lst, pos);

    if (lst->size == 1) {
        free(v);
        lst->head=NULL;
        lst->size=0;
        return;
    }

    v->prev->next=v->next;
    v->next->prev=v->prev;
    if (v == lst->head)
        lst->head=v->next;
    free(v);
    lst->size--;
}
void print_at(List *lst, int pos) {
    Node *n=get_node_at(lst, pos);
    if (!n) {
        printf("Just Error>\n");
        return;
    }
    printf("%.2f\n", n->data);
}

void print_all(List *lst) {
    if (lst->size == 0) {
        printf("Empty\n");
        return;
    }
    Node *cur=lst->head;
    for (int i=0; i < lst->size; i++) {
        printf("%.2f ", cur->data);
        cur=cur->next;
    }
    printf("\n");
}

void sort_ascending(List *lst) {
    if (lst->size < 2) return;

    int swapped;
    do {
        swapped=0;
        Node *cur=lst->head;
        for (int i=0; i < lst->size - 1; i++) {
            Node *next=cur->next;
            if (cur->data > next->data) {
                double t=cur->data;
                cur->data=next->data;
                next->data=t;
                swapped=1;
            }
            cur=cur->next;
        }
    } while (swapped);
}

void free_list(List *lst) {
    if (lst->size == 0) return;
    Node *cur=lst->head;
    for (int i=0; i < lst->size; i++) {
        Node *next=cur->next;
        free(cur);
        cur=next;
    }
    lst->head=NULL;
    lst->size=0;
}

int main() {
    List lst;
    init_list(&lst);

    int cmd;
    while (1) {
        printf("\n1-init 2-add 3-print 4-del 6-all 7-sort\n");
        if (scanf("%d", &cmd) != 1) break;

        if (cmd == 1) {
            free_list(&lst);
            init_list(&lst);
        } else if (cmd == 2) {
            int p;
            double v;
            scanf("%d %lf", &p, &v);
            insert_at(&lst, p, v);
        } else if (cmd == 3) {
            int p;
            scanf("%d", &p);
            print_at(&lst, p);
        } else if (cmd == 4) {
            int p;
            scanf("%d", &p);
            delete_at(&lst, p);
        } else if (cmd == 6) {
            print_all(&lst);
        } else if (cmd == 7) {
            sort_ascending(&lst);
        }
    }

    free_list(&lst);
    return 0;
}
