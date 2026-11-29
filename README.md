9. MPI пересылка данных.
Сделать параллельное суммирование без использования функции reduce. Только с Send/Recv.
Сначала попарно собрать, потом собрать из пар и т.д.

## Example of code running results:

Run test.cpp using 'mpiexec-np 4 Project1.exe', and the output is as follows:

```
G:\Параллельное программирование\MPI_Test\Project1\x64\Debug>mpiexec -np 4 Project1.exe
Process 3: initial local_sum = 4.0
Process 0: initial local_sum = 1.0
Process 1: initial local_sum = 2.0
Process 2: initial local_sum = 3.0
Step 1: process 3 sent 4.0 to process 2
Step 1: process 1 sent 2.0 to process 0
Step 1: process 2 received 4.0 from process 3, new sum = 7.0
Step 1: process 0 received 2.0 from process 1, new sum = 3.0
Step 2: process 2 sent 7.0 to process 0
Step 2: process 0 received 7.0 from process 2, new sum = 10.0

=== Final total sum = 10.0 ===
```

For 3 and 5 processes we have:

![运行结果](output.jpg)

```
G:\Параллельное программирование\MPI_Test\Project1\x64\Debug>mpiexec -np 3 Project1.exe
Process 0: initial local_sum = 1.0
Process 1: initial local_sum = 2.0
Process 2: initial local_sum = 3.0
Step 1: process 1 sent 2.0 to process 0
Step 2: process 2 sent 3.0 to process 0
Step 1: process 0 received 2.0 from process 1, new sum = 3.0
Step 2: process 0 received 3.0 from process 2, new sum = 6.0

=== Final total sum = 6.0 ===
```


```
G:\Параллельное программирование\MPI_Test\Project1\x64\Debug>mpiexec -np 5 Project1.exe
Process 3: initial local_sum = 4.0
Process 4: initial local_sum = 5.0
Process 2: initial local_sum = 3.0
Process 1: initial local_sum = 2.0
Process 0: initial local_sum = 1.0
Step 1: process 3 sent 4.0 to process 2
Step 4: process 4 sent 5.0 to process 0
Step 1: process 1 sent 2.0 to process 0
Step 1: process 2 received 4.0 from process 3, new sum = 7.0
Step 1: process 0 received 2.0 from process 1, new sum = 3.0
Step 2: process 2 sent 7.0 to process 0
Step 2: process 0 received 7.0 from process 2, new sum = 10.0
Step 4: process 0 received 5.0 from process 4, new sum = 15.0

=== Final total sum = 15.0 ===
```

