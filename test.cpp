#include <mpi.h>    // Подключение заголовочного файла библиотеки MPI
#include <stdio.h>  // Подключение стандартной библиотеки ввода-вывода (для printf)

int main(int argc, char** argv) {           // Главная функция программы
    MPI_Init(&argc, &argv);                 // Инициализация среды MPI

    int rank, size;                         // Объявление переменных: номер процесса и общее число процессов
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // Получение номера текущего процесса (rank)
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // Получение общего количества процессов (size)

    double local_sum = rank + 1.0;          // Вычисление локальной суммы каждым процессом (для демонстрации: rank + 1)
    printf("Process %d: initial local_sum = %.1f\n", rank, local_sum); // Вывод начального значения локальной суммы
    fflush(stdout);                         // Принудительный сброс буфера вывода, чтобы сообщения не перемешивались

    for (int step = 1; step < size; step *= 2) { // Цикл древовидной редукции: шаг удваивается на каждой итерации
        if (rank % (2 * step) == 0) {            // Проверка: является ли текущий процесс принимающим (получателем)
            if (rank + step < size) {            // Проверка, чтобы не выйти за пределы числа процессов
                double received;                 // Переменная для хранения принятого значения
                MPI_Recv(&received, 1, MPI_DOUBLE, rank + step, 0,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE); // Приём сообщения от процесса rank + step
                local_sum += received;           // Добавление принятого значения к локальной сумме
                printf("Step %d: process %d received %.1f from process %d, new sum = %.1f\n",
                       step, rank, received, rank + step, local_sum); // Вывод информации о приёме
                fflush(stdout);                  // Сброс буфера вывода
            }
        } else if (rank % (2 * step) == step) {  // Проверка: является ли текущий процесс отправляющим
            MPI_Send(&local_sum, 1, MPI_DOUBLE, rank - step, 0, MPI_COMM_WORLD); // Отправка локальной суммы процессу rank - step
            printf("Step %d: process %d sent %.1f to process %d\n",
                   step, rank, local_sum, rank - step); // Вывод информации об отправке
            fflush(stdout);                      // Сброс буфера вывода
        }
    }

    if (rank == 0) {                         // Только процесс с номером 0 выводит итоговый результат
        printf("\n=== Final total sum = %.1f ===\n", local_sum); // Вывод итоговой суммы
        fflush(stdout);                      // Сброс буфера вывода
    }

    MPI_Finalize();                          // Завершение работы среды MPI
    return 0;                                // Успешное завершение программы
}
