#include <iostream>
#include <iomanip>

int main() {
    int n;
    if (!(std::cin >> n)) return 0;
    for (int i = 1; i <= n; i++) {
        for (int k = 0; k < n - i; k++) {
            std::cout << std::setw(5) << "";
        }
        for (int j = 1; j <= i; j++) {
            std::cout << std::setw(5) << j;
        }
        if (i < n) std::cout << '\n';
    }
    return 0;
}
