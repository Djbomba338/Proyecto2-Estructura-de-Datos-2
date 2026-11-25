#include <cassert>
#include <string>
#include <iostream>
#include <limits>
using namespace std;

struct solucion{
    long long numero;
    long long* mejoresSumandos;
    string ret;

};

bool verificarColumna(int suma, char letra,int* corresponde, bool* usados,bool* puede0){
    int digito = suma % 10;
    int pos = letra - 'A';

    if (corresponde[pos] != -1) {
        return corresponde[pos] == digito;
    }

    return !usados[digito] && (digito != 0 || puede0[pos]);
}

void guardarSolucion(int k, string* sumandos,string resultado,int* corresponde, 
                    solucion*& mejor){
    
    long long numero = 0;
    long long valores[5] = {0};

    for (int i = 0; i < resultado.length(); i++) {
        numero = numero * 10 + corresponde[resultado[i] - 'A'];
    }

    if (mejor->numero != -1 && numero > mejor->numero) {
        return;
    }

    for (int i = 0; i < k; i++) {
        for (int j = 0; j < sumandos[i].length(); j++) {
            valores[i] = valores[i] * 10 + corresponde[sumandos[i][j] - 'A'];
        }
    }

    if (numero == mejor->numero) {
        for (int i = 0; i < k; i++) {
            if (valores[i] > mejor->mejoresSumandos[i]) {
                return;
            }

            if (valores[i] < mejor->mejoresSumandos[i]) {
                break;
            }
        }
    }

    mejor->numero = numero;
    mejor->ret = "";

    for (int i = 0; i < k; i++) {
        mejor->mejoresSumandos[i] = valores[i];

        if (i > 0) {
            mejor->ret += " + ";
        }

        mejor->ret += to_string(valores[i]);
    }

    mejor->ret += " = ";
    mejor->ret += to_string(numero);
}

void resolver(int columna, int fila, int suma,int k, string* sumandos,string resultado,
              int* corresponde, bool* usados, bool* puede0,solucion*& mejor){
    // Caso base
    if (columna == resultado.length()) {
        if (suma == 0) {
            guardarSolucion(k, sumandos, resultado,corresponde, mejor);
        }
        return;
    }

    // Procesar los sumandos
    if (fila < k) {

        if (columna >= sumandos[fila].length()) {
            resolver(columna, fila + 1, suma,k, sumandos, resultado,corresponde, usados, 
                    puede0, mejor);
            return;
        }

        char letra = sumandos[fila][sumandos[fila].length() - 1 - columna];

        int pos = letra - 'A';

        if (corresponde[pos] != -1) {
            resolver(columna, fila + 1, suma + corresponde[pos],
                     k, sumandos, resultado,
                     corresponde, usados, puede0, mejor);
            return;
        }

        for (int j = 0; j < 10; j++) {
            if (!usados[j] && (j != 0 || puede0[pos])) {

                corresponde[pos] = j;
                usados[j] = true;

                resolver(columna, fila + 1, suma + j,
                         k, sumandos, resultado,
                         corresponde, usados, puede0, mejor);

                corresponde[pos] = -1;
                usados[j] = false;
            }
        }

        return;
    }

    // Verificar el resultado de la columna
    char letra = resultado[resultado.length() - 1 - columna];
    int pos = letra - 'A';
    int digito = suma % 10;

    if (!verificarColumna(suma, letra, corresponde, usados, puede0)) {
        return;
    }

    bool nuevaAsignacion = corresponde[pos] == -1;

    if (nuevaAsignacion) {
        corresponde[pos] = digito;
        usados[digito] = true;
    }

    resolver(columna + 1, 0, suma / 10,
             k, sumandos, resultado,
             corresponde, usados, puede0, mejor);

    if (nuevaAsignacion) {
        corresponde[pos] = -1;
        usados[digito] = false;
    }
}

int main()
{
    int t = 0;
    cin >> t;

    string* ret = new string[t];
    for(int i =0; i < t; i++){
        int k = 0;
        cin >> k;

        string * sumandos = new string[k];
        for(int j = 0; j< k; j++){
            string sumando = "";
            cin >> sumando;
            sumandos[j] = sumando;
        }
        string resultado = "";
        cin >> resultado;
        
        bool* usados = new bool[10];
        bool* puede0 = new bool[26];
        int* corresponde = new int[26];
         
        for (int j = 0; j < 10; j++) {
            usados[j] = false;
        }

        for (int j = 0; j < 26; j++) {
            puede0[j] = true;
            corresponde[j] = -1;
        }

        bool posible = true;

        for (int j = 0; j < k; j++) {

            if (sumandos[j].length() > 1) {
                puede0[sumandos[j][0] - 'A'] = false;
            }

            if (sumandos[j].length() > resultado.length()) {
                posible = false;
            }
        }

        if (resultado.length() > 1) {
            puede0[resultado[0] - 'A'] = false;
        }

        solucion* sol = new solucion;
        sol->ret = "imposible";
        sol->mejoresSumandos = new long long[k];
        sol->numero = -1;

        if (posible) {
            resolver(0, 0, 0, k, sumandos, resultado,
                     corresponde, usados, puede0, sol);
        }

        ret[i] = sol->ret;

        delete[] sumandos;
        delete[] usados;
        delete[] puede0;
        delete[] corresponde;
        delete[] sol->mejoresSumandos;
        delete sol;
    }

    for (int i = 0; i < t; i++) {
        cout << ret[i] << endl;
    }

    delete[] ret;

    return 0;
}
