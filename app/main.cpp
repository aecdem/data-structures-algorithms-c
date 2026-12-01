#include <iostream>
#include "linked_list.h"
#include "doubly_linked_list.h"
#include "stack.h"
#include "queue.h"
#include "heap.h"
#include "priority_queue.h"
#include "binary_tree.h"
#include "map.h"
#include "quicksort.h"
#include "insertion_sort.h"
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include "linear_search.h"
#include "binary_search.h"


static const int NB_SEARCH = 500;


void demo_datastract()
{
    std::cout << "======= Linked list: tasks =======\n";
    
    Linked_list* tasks = ll_create();
    if(tasks == NULL) return;

    ll_push_back(tasks, 12);
    ll_push_back(tasks, 13);
    ll_push_back(tasks, 14);
    
    std::cout << "Tasks: \n";
    ll_print(tasks);
    
    std::cout << "Is task 12 present ? " << (ll_find(tasks, 12) ? "Yes\n" : "No\n");

    ll_remove(tasks, 12);
    std::cout << "After removing 12: \n";
    ll_print(tasks);

    ll_destroy(tasks);

    // doubly linked list
    std::cout << "\n======= Doubly linked list: browser history =======\n";

    DList* history = dll_create();
    if (history == NULL) return;

    dll_push_back(history, 1);   // page 1
    dll_push_back(history, 2);   // page 2
    dll_push_back(history, 3);   // page 3

    std::cout << "History (oldest -> newest): ";
    dll_print(history);
    std::cout << "History (newest -> oldest): ";
    dll_print_reverse(history);

    dll_pop_back(history);       // bouton "retour" : on quitte la page 3
    std::cout << "After going back: ";
    dll_print(history);

    dll_destroy(history);

    // stack
    std::cout << "\n======= Stack: undo history =======\n";

    Stack* undo = stack_create();
    if (undo == NULL) return;

    stack_push(undo, 1);   // action 1
    stack_push(undo, 2);   // action 2
    stack_push(undo, 3);   // action 3
    std::cout << "Actions done: 3, stack size = " << stack_size(undo) << "\n";

    int action = 0;
    while (stack_pop(undo, &action))
        std::cout << "Undo action " << action << "\n";   // 3, puis 2, puis 1

    stack_destroy(undo);


    // queue
    std::cout << "\n======= Queue: print jobs =======\n";

    Queue* jobs = queue_create();
    if (jobs == NULL) return;

    queue_enqueue(jobs, 101);   // document 101 envoyé en premier
    queue_enqueue(jobs, 102);
    queue_enqueue(jobs, 103);
    std::cout << "Jobs waiting: " << queue_size(jobs) << "\n";

    int job = 0;
    while (queue_dequeue(jobs, &job))
        std::cout << "Printing job " << job << "\n";   // 101, puis 102, puis 103

    queue_destroy(jobs);

    //heap
    std::cout << "\n======= Heap: best scores =======\n";

    Heap* scores = heap_create();
    if (scores == NULL) return;

    int values[] = {40, 10, 90, 25, 70};
    for (int v : values) heap_push(scores, v);

    std::cout << "Internal array: ";
    heap_print(scores);                       // ordre du tableau, le maximum en premier

    std::cout << "Scores from best to worst: ";
    int score = 0;
    while (heap_pop(scores, &score)) std::cout << score << " ";   // 90 70 40 25 10
    std::cout << "\n";

    heap_destroy(scores);

    //priority queue
    std::cout << "\n======= Priority queue: emergency room =======\n";

    PriorityQueue* er = pq_create();
    if (er == NULL) return;

    // (numéro de patient, gravité de 1 à 5)
    pq_push(er, 1, 2);
    pq_push(er, 2, 5);   // urgence vitale
    pq_push(er, 3, 2);   // même gravité que le patient 1, arrivé après lui
    pq_push(er, 4, 4);

    int patient = 0, severity = 0;
    while (pq_pop(er, &patient, &severity))
        std::cout << "Patient " << patient << " (severity " << severity << ")\n";   // 2, 4, 1, 3

    pq_destroy(er);

    // Binrary tree
    std::cout << "\n======= Binary search tree: student IDs =======\n";

    BinaryTree* ids = bt_create();
    if (ids == NULL) return;

    int students[] = {50, 30, 70, 20, 40, 60, 80};
    for (int s : students) bt_insert(ids, s);

    std::cout << "Sorted IDs (inorder): ";
    bt_print_inorder(ids);                                        // 20 30 40 50 60 70 80
    std::cout << "Height: " << bt_height(ids) << "\n";            // 3
    std::cout << "Is 60 registered ? " << (bt_contains(ids, 60) ? "Yes" : "No") << "\n";

    bt_remove(ids, 30);                                           // nœud à deux enfants
    std::cout << "After removing 30: ";
    bt_print_inorder(ids);                                        // 20 40 50 60 70 80

    bt_destroy(ids);
    

    //Map
    std::cout << "\n======= Map: product stock (id -> quantity) =======\n";

    Map* stock = map_create();
    if (stock == NULL) return;

    map_put(stock, 1003, 12);
    map_put(stock, 1001, 5);
    map_put(stock, 1002, 0);
    std::cout << "Stock: ";
    map_print(stock);                         // {1001: 5, 1002: 0, 1003: 12}

    map_put(stock, 1001, 8);                  // réassort : mise à jour de la quantité
    int quantity = 0;
    if (map_get(stock, 1001, &quantity))
        std::cout << "Product 1001 after restock: " << quantity << "\n";   // 8

    map_remove(stock, 1002);                  // produit retiré du catalogue
    std::cout << "After removing 1002: ";
    map_print(stock);                         // {1001: 8, 1003: 12}

    map_destroy(stock);
}

void print_tab(int* t, size_t n, size_t limit = 10)
{
    if(n > limit) n = limit;
    printf("[");
    for(size_t i = 0; i < n; i++)
    {
        printf("-%d-", t[i]);
    }
    printf("]\n");
}

void demo_sort_algo(size_t n = 100)
{
    printf("n gived is %ld\n", n);
    srand(time(NULL)); 

    int *tab1 = (int*)(malloc(n * sizeof(int)));
    int *tab2 = (int*)(malloc(n * sizeof(int)));

    for(size_t i = 0; i < n; i++)
    {
        int tmp = rand();
        tab1[i] = tmp;
        tab2[i] = tmp;
    }

    //     double seconds1 = 0;
    // for(int k = 0; k < 10; k++)
    // {
    //     timespec start1, end1;
    //     clock_gettime(CLOCK_MONOTONIC, &start1);
    //     quicksort(tab1, n);
    //     clock_gettime(CLOCK_MONOTONIC, &end1);
    //     seconds1 += (end1.tv_sec - start1.tv_sec) + (end1.tv_nsec - start1.tv_nsec) / 1e9;
    // }

    timespec start1, end1;
    clock_gettime(CLOCK_MONOTONIC, &start1);
    quicksort(tab1, n);
    clock_gettime(CLOCK_MONOTONIC, &end1);

    double seconds = (end1.tv_sec - start1.tv_sec) + (end1.tv_nsec - start1.tv_nsec) / 1e9;

    printf("QuickSort takes %f second for n = %ld \n", seconds, n);


    timespec start2, end2;
    clock_gettime(CLOCK_MONOTONIC, &start2);
    insertion_sort(tab2, n);
    clock_gettime(CLOCK_MONOTONIC, &end2);

    double seconds2 = (end2.tv_sec - start2.tv_sec) + (end2.tv_nsec - start2.tv_nsec) / 1e9;

    printf("Insertion sort takes %f second for n = %ld \n", seconds2, n);

}

void demo_linear_search()
{
    int t[9] = {8, 2, 4, 7, 1, 3, 9, 6, 5};

    printf("Table: \n");
    print_tab(t, 9);

    printf("Is 3 on the table ? \n");
    ptrdiff_t result = linear_search(t, 9, 3);
    if(result < 0)
    {
        printf("3 is not on the table \n");
    }
    else {
        printf("3 is on the table at position %ld \n", result);
    }


    printf("Is 10 on the table ? \n");
    ptrdiff_t result1 = linear_search(t, 9, 10);
    if(result1 < 0)
    {
        printf("10 is not on the table \n");
    }
    else {
        printf("10 is on the table at position %ld \n", result1);
    }
}


static double elapsed_ms(timespec start, timespec end)
{
    return (end.tv_sec - start.tv_sec) * 1e3
         + (end.tv_nsec - start.tv_nsec) / 1e6;
}

static double time_searches(int *t, size_t n, const int *targets,
                            bool binary, int *found)
{
    timespec start, end;
    int count = 0;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int k = 0; k < NB_SEARCH; k++) {
        ptrdiff_t r = binary ? binary_search(t, n, targets[k])
                             : linear_search(t, n, targets[k]);
        if (r != -1)
            count++;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);

    *found = count;
    return elapsed_ms(start, end);
}


static void bench_search(size_t n)
{
    int *t = (int *)malloc(n * sizeof(int));
    if (t == NULL) {
        fprintf(stderr, "malloc failed for n = %zu\n", n);
        return;
    }

    // Valeurs paires uniquement : 0, 2, 4, ..., 2n-2
    for (size_t i = 0; i < n; i++)
        t[i] = 2 * (rand() % (int)n);
    quicksort(t, n);                       // hors chrono

    // Cibles présentes (une case du tableau) et absentes (impaires)
    int present[NB_SEARCH], absent[NB_SEARCH];
    for (int k = 0; k < NB_SEARCH; k++) {
        present[k] = t[rand() % n];
        absent[k]  = 2 * (rand() % (int)n) + 1;
    }

    int f_lp, f_la, f_bp, f_ba;
    double lin_pres = time_searches(t, n, present, false, &f_lp);
    double lin_abs  = time_searches(t, n, absent,  false, &f_la);
    double bin_pres = time_searches(t, n, present, true,  &f_bp);
    double bin_abs  = time_searches(t, n, absent,  true,  &f_ba);

    double ratio = (bin_abs > 0) ? lin_abs / bin_abs : 0;

    printf("%-9zu %12.3f %12.3f %12.4f %12.4f %10.0f   found %d/%d/%d/%d\n",
           n, lin_pres, lin_abs, bin_pres, bin_abs, ratio,
           f_lp, f_la, f_bp, f_ba);

    free(t);
}



int main(int argc, char* argv[])
{
    
    // int t[9] = {8, 2, 4, 7, 1, 3, 9, 6, 5};

    // printf("Table: \n");
    // print_tab(t, 9);

    // quicksort(t, 9);

    // printf("Table after quicksort: \n");
    // print_tab(t, 9);

    // printf("Is 3 on the table ? \n");
    // ptrdiff_t result = binary_search(t, 9, 3);
    // if(result < 0)
    // {
    //     printf("3 is not on the table \n");
    // }
    // else {
    //     printf("3 is on the table at position %ld \n", result);
    // }


    // printf("Is 10 on the table ? \n");
    // ptrdiff_t result1 = binary_search(t, 9, 10);
    // if(result1 < 0)
    // {
    //     printf("10 is not on the table \n");
    // }
    // else {
    //     printf("10 is on the table at position %ld \n", result1);
    // }

    // printf("Table after insertion sort\n");
    // print_tab(t, 9);

    

    srand(42);   // graine fixe : mêmes tableaux à chaque exécution

    const size_t sizes[] = {100, 1000, 10000, 100000, 1000000};

    printf("%d recherches par serie, temps totaux en ms\n", NB_SEARCH);
    printf("%-9s %12s %12s %12s %12s %10s\n",
           "N", "lin_pres", "lin_abs", "bin_pres", "bin_abs", "ratio_abs");

    for (size_t n : sizes)
        bench_search(n);


    return 0;
}