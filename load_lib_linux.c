#include "load_lib.h"
#include <stdio.h>
#include <dlfcn.h>

void LoadRunArray(const char *libname, int arr[], int size) {
    void* lib = dlopen(libname, RTLD_LAZY);
    
    if (!lib) {
        printf("Cannot open library '%s': %s\n", libname, dlerror());
        return;
    }

    ArrayFunc func = (ArrayFunc)dlsym(lib, "replace_positive_with_zero_array");
    
    if (func == NULL) {
        printf("Cannot load function 'replace_positive_with_zero_array': %s\n", dlerror());
    } else {
        func(arr, size);
    }

    dlclose(lib);
}

void LoadRunMatrix(const char *libname, int mat[8][8]) {
    void* lib = dlopen(libname, RTLD_LAZY);
    
    if (!lib) {
        printf("Cannot open library '%s': %s\n", libname, dlerror());
        return;
    }

    MatrixFunc func = (MatrixFunc)dlsym(lib, "replace_positive_with_zero_matrix");
    
    if (func == NULL) {
        printf("Cannot load function 'replace_positive_with_zero_matrix': %s\n", dlerror());
    } else {
        func(mat);
    }

    dlclose(lib);
}