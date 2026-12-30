#include <iostream>
#include <vector>
using namespace std;

struct Resistor {
    int a, b;
    double r;
};

void parallel(vector<Resistor>& res) {
    // Kontrollojme cdo cift rezistencash nese jane lidhur ne te njejtat nyja
    for(int i = 0; i < res.size(); i++){
        for(int j = i + 1; j < res.size(); j++){
            if((res[i].a == res[j].a && res[i].b == res[j].b)
             || (res[i].a == res[j].b && res[i].b == res[j].a)){
                // Vleresojme rezistencen ekuivalente
                res[i].r = res[i].r * res[j].r / (res[i].r + res[j].r);
                res.erase(res.begin() + j);
            }
        }
    }
}

void series(vector<Resistor>& res, int n){
    // Gjejme numrin e elementeve te lidhur ne cdo nyje
    for (int node = 1; node < n-1; node++) {
        vector<int> degree;
        for(int i = 0; i < res.size(); i++){
            if(res[i].a == node || res[i].b == node){
                degree.push_back(i);
            }
        }
        // Nese ka vetem dy element, gjejme ekuivalenten
        if (degree.size() == 2) {
            int x = degree[0];
            int y = degree[1];
            int start = (res[x].a == node) ? res[x].b : res[x].a;
            int end = (res[y].a == node) ? res[y].b : res[y].a;
            res[x] = {start, end, res[x].r + res[y].r};
            res.erase(res.begin() + y);
        }
    }
}



int main() {
    int n, m;
    cout << "Numri i nyjeve: ";
    cin >> n;
    cout << "Numri i rezistencave: ";
    cin >> m;

    vector<Resistor> res(m);
    for(int i = 0; i < m; i++){
        cout << "Rezistenca " << i + 1 << ": \n";
        cout << "nyja 1: ";
        cin >> res[i].a;
        res[i].a--;
        cout << "nyja 2: ";
        cin >> res[i].b;
        res[i].b--;
        cout << "rezistenca (ohm): ";
        cin >> res[i].r;
    }

    int oldM;
    do{
        oldM = res.size();
        parallel(res);
        series(res, n);
    }while(res.size() < oldM);
    if(res.size() != 1){
        cerr << "Qarku nuk thjeshtohet dot vetem me seri dhe paralel!\n";
        return 1;
    }
    cout << "Rezistenca ekuivalente = " << res[0].r << " ohm.\n";
    return 0;
}