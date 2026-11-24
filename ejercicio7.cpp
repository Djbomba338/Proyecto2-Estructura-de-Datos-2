#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;
long long contarRemontadas(int arr[], int aux[],int inicio, int fin) {

    if (inicio >= fin) {
        return 0;
    }
    int medio = (inicio + fin) / 2;
    long long izquierda = contarRemontadas(arr, aux, inicio, medio);
    long long derecha = contarRemontadas(arr, aux, medio + 1, fin);
    long long cruzadas = 0;
    int j = medio + 1;

    for (int i = inicio; i <= medio; i++) {
        while (j <= fin && arr[i] > 2LL * arr[j]) {
            j++;
        }

        cruzadas += j - (medio + 1);
    }

    int i = inicio;
    j = medio + 1;
    int k = inicio;

    while (i <= medio && j <= fin) {
        if (arr[i] <= arr[j]) {
            aux[k++] = arr[i++];
        } else {
            aux[k++] = arr[j++];
        }
    }

    while (i <= medio) {
        aux[k++] = arr[i++];
    }

    while (j <= fin) {
        aux[k++] = arr[j++];
    }

    for (int p = inicio; p <= fin; p++) {
        arr[p] = aux[p];
    }


    return izquierda + derecha + cruzadas ;
}

int main()
{
    int n;
    cin >> n;

    int* arr = new int[n];
    int* aux = new int[n];

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << contarRemontadas(arr, aux, 0, n - 1);

    delete[] arr;
    delete[] aux;

    return 0;
    
}