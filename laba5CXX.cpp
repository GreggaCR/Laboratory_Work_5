#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <gmp.h>

// классический алгоритм проверки числа на простоту

/*bool classic_alg(mpz_t n){
    if (mpz_cmp_ui(n, 2) < 0)
        return false;
    if (mpz_cmp_ui(n, 2) == 0 || mpz_cmp_ui(n, 3) == 0)
        return true; // 2 и 3 простые
    if (mpz_tstbit(n, 0) == 0)
        return false;


    mpz_t i, limit, rem;
    mpz_inits(i, limit, rem, NULL);

    mpz_sqrt(limit,n); //нахожу квадртный корень из n
    mpz_set_ui(i,3); //начинаю с 3 (до корня из n)

    while( mpz_cmp(i,limit) <= 0){
        mpz_mod(rem,n,i);
        if(mpz_cmp_ui(rem,0) == 0){
            mpz_clears(i,limit,rem, NULL);
            return false;
            }

            mpz_add_ui(i,i,2); // шаг 2, так как мы пропускаем четные числа

        }
    mpz_clears(i,limit,rem,NULL);
    return true;




    }*/

// Функция теста Миллера-Рабина
// n — число для проверки, k — количество раундов (в теории рекомендовано 20)
bool miller_rabin_test(mpz_t n, int k)
{

    if (mpz_cmp_ui(n, 2) < 0)
        return false;
    if (mpz_cmp_ui(n, 2) == 0 || mpz_cmp_ui(n, 3) == 0)
        return true; // 2 и 3 простые
    if (mpz_tstbit(n, 0) == 0)
        return false;

    // Представление n - 1 = 2^s * d
    // Нам нужно вынести все двойки из (n-1)
    mpz_t d, n_minus_1, a, x, n_minus_1_val;
    mpz_inits(d, n_minus_1, a, x, n_minus_1_val, NULL);

    mpz_sub_ui(n_minus_1, n, 1);
    mpz_set(n_minus_1_val, n_minus_1); // Сохраняем значение n-1 для сравнений
    mpz_set(d, n_minus_1);             // Начинаем поиск d с n-1

    unsigned long s = 0;

    while (mpz_tstbit(d, 0) == 0)
    {
        mpz_fdiv_q_2exp(d, d, 1);
        s++;
    }

    // Настройка генератора случайных чисел (для выбора 'a')
    gmp_randstate_t state;
    gmp_randinit_default(state);
    gmp_randseed_ui(state, std::chrono::system_clock::now().time_since_epoch().count());

    // Цикл повторения k раз
    bool is_prime = true;
    for (int i = 0; i < k; i++)
    {

        // Выбираем случайное 'a' в диапазоне [2, n - 2]
        // mpz_urandomm генерирует число от 0 до (n_minus_1 - 1)
        mpz_urandomm(a, state, n_minus_1);
        if (mpz_cmp_ui(a, 2) < 0)
            mpz_add_ui(a, a, 2); // Если а < 2, делаем его минимум 2

        // Вычисляем x = a^d % n ---
        // Это модульное возведение в степень
        mpz_powm(x, a, d, n);

        // Если x == 1 или x == n - 1, тест для этого 'a' пройден (число "вероятно простое")
        if (mpz_cmp_ui(x, 1) == 0 || mpz_cmp(x, n_minus_1_val) == 0)
            continue;

        // Цикл по r от 1 до s - 1
        bool composite = true;
        for (unsigned long r = 1; r < s; r++)
        {
            mpz_powm_ui(x, x, 2, n); // x = x^2 % n

            // Если получили n - 1, значит число прошло проверку для этого 'a'
            if (mpz_cmp(x, n_minus_1_val) == 0)
            {
                composite = false;
                break;
            }
        }

        // Если ни одно условие не выполнилось — число точно составное
        if (composite)
        {
            is_prime = false;
            break;
        }
    }

    mpz_clears(d, n_minus_1, a, x, n_minus_1_val, NULL);
    gmp_randclear(state);
    return is_prime;
}

int main()
{

    std::ifstream infile("inputJUL.txt");
    if (!infile.is_open())
    {
        std::cerr << "Ошибка: Файл inputJUL.txt не найден!" << std::endl;
        return 1;
    }

    mpz_t n;
    mpz_init(n);
    std::string line;
    int count = 1;

    // Читаем файл построчно
    while (std::getline(infile, line))
    {
        if (line.empty())
            continue;

        // Переводим строку в формат длинного числа GMP
        mpz_set_str(n, line.c_str(), 10);

        // ЗАМЕНИРЯЕМ ПЕРВОЕ ЧИСЛО
        /*if(count == 1){
            std::cout << "ЗАПУСК КЛАССИЧЕСКОГО АЛГОРИТМА ДЛЯ ПЕРВОГО ЧИСЛА"<<std::endl;

            auto s_start = std::chrono::high_resolution_clock::now();
            bool res_classic = classic_alg(n);

            auto s_end = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> s_diff = s_end - s_start;
            std::cout << "№" << count << " | Длина: " << line.length() << " | "
                  << (res_classic ? "ПРОСТОЕ " : "СОСТАВНОЕ")
                  << " | " << s_diff.count() << " сек." << std::endl;


            }*/
        // начало теста МИллера-Рабина
        auto start = std::chrono::high_resolution_clock::now();

        // Выполняем тест (k=20)
        bool result = miller_rabin_test(n, 20);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> diff = end - start;

        std::cout << "№" << count << " | Длина: " << line.length() << " | "
                  << (result ? "ПРОСТОЕ " : "СОСТАВНОЕ")
                  << " | " << diff.count() << " сек." << std::endl;
        count++;
    }

    mpz_clear(n);
    return 0;
}
