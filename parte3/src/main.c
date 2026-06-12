#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>       // API para controle de GPIO



#define STACK_SIZE 4096

// semaforo
K_SEM_DEFINE(vitrine_sem, 0, 10);

// definir funcoes das threads
void padeiro_thread(void *arg1, void *arg2, void *arg3) {
    while (1) {
        k_sleep(K_MSEC(1000));
        k_sem_give(&vitrine_sem);
        printk("Padeiro produziu: %d\n", k_sem_count_get(&vitrine_sem));
    }
}
void cliente_thread(void *arg1, void *arg2, void *arg3) {
    while (1) {
        k_sleep(K_MSEC(1500));
        k_sem_take(&vitrine_sem, K_FOREVER);
        printk("Cliente consumiu: %d\n", k_sem_count_get(&vitrine_sem));
    }
}

// Definir os threads para processador
K_THREAD_DEFINE(padeiro_tid, STACK_SIZE, padeiro_thread,
                NULL, NULL, NULL,
                2, 0, 0);

K_THREAD_DEFINE(cliente_tid, STACK_SIZE, cliente_thread,
                NULL, NULL, NULL,
                2, 0, 0);  



void main(void)
{

    while (1)
    {
        k_sleep(K_FOREVER);
    }
}