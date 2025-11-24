#include <iostream> 
#include <cmath> 
#include <fstream> 
using namespace std; 

int main(){ 
    setlocale (LC_ALL, "UA"); 

    double a, b, h; 
    int n; 
    cout << "Введіть a, b, h, n: "; 
    cin >> a >> b >> h >> n; 

    if ((a > b) || (h <= 0) || (n < 2)){ 
        cout << "Невірні дані."; 
        return 0; 
    } 

    char choice; 
    cout << "Записати результати у файл? (y/n): "; 
    cin >> choice; 

    ofstream fout;
    bool useFile = false; 
    if (choice == 'y' || choice == 'Y'){ 
        fout.open("results.txt"); 
        if (!fout){ 
            cout << "Помилка відкриття файлу"; 
            return 0; 
        }
        useFile = true; 
    } 

   double x = a; 
   while (x <= b + 1e-9){ 
    double y = 0; 
    
    if (x >= 0){     
        for (int i = 1; i <= n - 2; i++){ 
            y += pow(i - x, 2); 
        } 
    }  
    else { 
        for(int i = 0; i <= n; i++){ 
            double product = 1.0; 
            for(int j = i; j <= n-1; j++){ 
                product *= (i - j); 
            } 
            y += product; 
        } 
    } 
    
    cout << "Відповідь: x = " << x << "   " << "y = "  << y << endl; 
    if (useFile) { 
        fout << "Відповідь: x = " << x << "   " << "y = "  << y << endl; 
    }

    x += h; 
   } 

   if (useFile) { 
    fout.close(); 
    cout << "Результати записані у файл results.txt" << endl; 
   } 

    return 0; 
}