#include <iostream>
#include <list>

using namespace std;

int somar(int n1, int n2) {

    int soma = 0;
    int pos = 0;
    list<int> numeros;
    
    for (int i = n1; i <= n2; i++) {
        numeros.push_back(i);
    }

    for (int num : numeros) {
        if (pos % 2 == 0) {
            soma += num;
        }
        pos++; 
    }

    return soma;
}

int main() {
    int resultado;
    int numero1, numero2;

    cout << "Diz-me o primeiro numero: ";
    cin >> numero1;

    cout << "Diz-me o segundo numero: ";
    cin >> numero2;

    resultado = somar(numero1, numero2);

    cout << "\nA soma dos numeros intermitentes e: " << resultado << "\n";

    return 0;
}

