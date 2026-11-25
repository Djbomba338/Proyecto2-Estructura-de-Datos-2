#include <algorithm>
#include <string>
#include <iostream>

using namespace std;

int maxLikes(int i, int dif,int limite, int ant, int*** mat,int* a, int* likes ){
    if(i == limite ){
        return 0;
    };

    if(mat[i][dif][ant] != -1){
       return mat[i][dif][ant];
    };

    int nuevaDif = dif + a[i];
    int noBailo = maxLikes(i + 1, nuevaDif,limite,0 ,mat,a,likes);
    int ret = 0;

    if(nuevaDif > 0){
        int nuevosLikes = 0;
        int bailo = maxLikes(i+1, nuevaDif-1,limite,1,mat,a,likes );
        if(ant == 0){
            nuevosLikes = likes[i];
        }else{
            nuevosLikes = likes[i]/2;
        };
        ret =max(nuevosLikes + bailo,noBailo);
    }else{
        ret = noBailo;
    };

    mat[i][dif][ant] = ret;

    return ret;

};

int main()
{
    int k;
    cin >> k;
    int* esGol = new int[k];
    int* likes = new int[k];
    for(int i =0 ;i<k; i++){
        esGol[i] = 0;
        likes[i] = 0;
    }
    for(int i =0 ;i<k; i++){
        int g = 0;
        cin >> g;
        esGol[i] = g;
    }
    for(int i =0 ;i<k; i++){
        int l = 0;
        cin >> l;
        likes[i] = l;
    }

    int*** mat = new int**[k + 1];

    for (int i = 0; i <= k; i++) {
        mat[i] = new int*[k + 1];

        for (int dif = 0; dif <= k; dif++) {
            mat[i][dif] = new int[2];

            for (int ant = 0; ant < 2; ant++) {
                mat[i][dif][ant] = -1;
            }
        }
    }

    int ret = maxLikes(0,0,k,0,mat,esGol,likes);
    cout << ret;
    return 0;
}