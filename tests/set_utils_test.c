#include "acutest.h"
#include "set_utils.h"

int comp(Pointer a, Pointer b){
    return *(int*)a - *(int*)b;
}

void test_set_find_eq_or_greater(){
    Set set = set_create(comp, NULL);
    TEST_ASSERT(set != NULL);

    //Εισαγωγή στοιχείων στο set
    int a = 5, b = 10, c = 15;
    set_insert(set, &a);
    set_insert(set, &b);
    set_insert(set, &c);

    //Έλεγχος οτι τα στοιχεία υπάρχουν στο set
    TEST_ASSERT(set_find_eq_or_greater(set, &a) == &a);
    TEST_ASSERT(set_find_eq_or_greater(set, &b) == &b);
    TEST_ASSERT(set_find_eq_or_greater(set, &c) == &c);

    //Έλεχγος διάφορων περιπτώσεων για την τιμή του value
    int d = 8, e = 13, f = 20;
    TEST_ASSERT(set_find_eq_or_greater(set, &d) == &b);
    TEST_ASSERT(set_find_eq_or_greater(set, &e) == &c);
    TEST_ASSERT(set_find_eq_or_greater(set, &f) == NULL);

    set_destroy(set);
}

void test_set_find_eq_or_smaller(){
    Set set = set_create(comp, NULL);
    TEST_ASSERT(set != NULL);

    //Εισαγωγή στοιχείων στο set
    int a = 5, b = 10, c = 15;
    set_insert(set, &a);
    set_insert(set, &b);
    set_insert(set, &c);

    //Έλεγχος οτι τα στοιχεία υπάρχουν στο set
    TEST_ASSERT(set_find_eq_or_smaller(set, &a) == &a);
    TEST_ASSERT(set_find_eq_or_smaller(set, &b) == &b);
    TEST_ASSERT(set_find_eq_or_smaller(set, &c) == &c);

    //Έλεχγος διάφορων περιπτώσεων για την τιμή του value
    int d = 2, e = 7, f = 13;
    TEST_ASSERT(set_find_eq_or_smaller(set, &d) == NULL);
    TEST_ASSERT(set_find_eq_or_smaller(set, &e) == &a);
    TEST_ASSERT(set_find_eq_or_smaller(set, &f) == &b);

    set_destroy(set);
}


TEST_LIST = {
    { "test_set_find_eq_or_greater", test_set_find_eq_or_greater },
    { "test_set_find_eq_or_smaller", test_set_find_eq_or_smaller },
    { NULL, NULL } 
};
