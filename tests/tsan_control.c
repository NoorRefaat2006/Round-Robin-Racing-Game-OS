/* Control program: deliberately unsynchronised counter. Used only to prove
   that the ThreadSanitizer build in this environment does report data races. */
#include <pthread.h>
#include <stdio.h>
int counter = 0;
void *worker(void *arg) { (void)arg; for (int i = 0; i < 100000; i++) counter++; return NULL; }
int main(void) {
    pthread_t t[2];
    pthread_create(&t[0], NULL, worker, NULL);
    pthread_create(&t[1], NULL, worker, NULL);
    pthread_join(t[0], NULL); pthread_join(t[1], NULL);
    printf("counter = %d\n", counter);
    return 0;
}
