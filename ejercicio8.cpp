#include <cassert>
#include <string>
#include <iostream>
#include <limits>

using namespace std;

int main(){
    int n , W , L0 , L1, L2, L3;
    cin >> n >> W;
    cin >> L0 >> L1 >> L2 >> L3;
    int* pesos = new int[n];
    int* valores = new int[n];
    int* categorias = new int[n];

    for (int i = 0; i < n; i++) {
        cin >> pesos[i] >> valores[i] >> categorias[i];
    }

    int****** dp = new int*****[n + 1];
    for (int i = 0; i <= n; i++) {
        dp[i] = new int****[W + 1];
        for (int w = 0; w <= W; w++) {
            dp[i][w] = new int***[L0 + 1];
            for (int l0 = 0; l0 <= L0; l0++) {
                dp[i][w][l0] = new int**[L1 + 1];
                for (int l1 = 0; l1 <= L1; l1++) {
                    dp[i][w][l0][l1] = new int*[L2 + 1];
                    for (int l2 = 0; l2 <= L2; l2++) {
                        dp[i][w][l0][l1][l2] = new int[L3 + 1]();
                    }
                }
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            for (int l0 = 0; l0 <= L0; l0++) {
                for (int l1 = 0; l1 <= L1; l1++) {
                    for (int l2 = 0; l2 <= L2; l2++) {
                        for (int l3 = 0; l3 <= L3; l3++) {
                            dp[i][w][l0][l1][l2][l3] = dp[i - 1][w][l0][l1][l2][l3];
                            if (pesos[i - 1] <= w) {
                                if (categorias[i - 1] == 0 && l0 > 0) {
                                    dp[i][w][l0][l1][l2][l3] = max(dp[i][w][l0][l1][l2][l3],
                                    valores[i - 1] + dp[i - 1][w - pesos[i - 1]][l0 - 1][l1][l2][l3]);
                                }
                                else if (categorias[i - 1] == 1 && l1 > 0) {
                                    dp[i][w][l0][l1][l2][l3] = max(dp[i][w][l0][l1][l2][l3],
                                    valores[i - 1] + dp[i - 1][w - pesos[i - 1]][l0][l1 - 1][l2][l3]);
                                }
                                else if (categorias[i - 1] == 2 && l2 > 0) {
                                    dp[i][w][l0][l1][l2][l3] = max(dp[i][w][l0][l1][l2][l3],
                                    valores[i - 1] + dp[i - 1][w - pesos[i - 1]][l0][l1][l2 - 1][l3]);
                                }
                                else if (categorias[i - 1] == 3 && l3 > 0) {
                                    dp[i][w][l0][l1][l2][l3] = max(dp[i][w][l0][l1][l2][l3],
                                    valores[i - 1] + dp[i - 1][w - pesos[i - 1]][l0][l1][l2][l3 - 1]);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    cout << dp[n][W][L0][L1][L2][L3] << endl;

    for (int i = 0; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            for (int l0 = 0; l0 <= L0; l0++) {
                for (int l1 = 0; l1 <= L1; l1++) {
                    for (int l2 = 0; l2 <= L2; l2++) {
                        delete[] dp[i][w][l0][l1][l2];
                    }
                    delete[] dp[i][w][l0][l1];
                }
                delete[] dp[i][w][l0];
            }
            delete[] dp[i][w];
        }
        delete[] dp[i];
    }
    delete[] dp;

    delete[] pesos;
    delete[] valores;
    delete[] categorias;

    return 0;
}