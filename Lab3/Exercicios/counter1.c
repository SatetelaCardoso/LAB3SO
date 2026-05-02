/*
 * thread.c - counter thread
 */

#include <stdio.h>
#include <pthread.h>


int Counter = 0;
pthread_mutex_t Mutex;

void* thr_incr(void* ptr)
{
   
      while (Counter < 20) {
         Counter++;
      }
   
   return NULL;
}

void* trr_inc_even(void* counter){
  int i=0;
   pthread_mutex_lock(&Mutex);
   if(Counter%2==0 && Counter<20){
      Counter++;
      /**while(i<=20){
          counter=counter + i;
          i++;
      }*/
   }
   pthread_mutex_unlock(&Mutex);

   printf("[E] Counter = %d\n",Counter);


   return NULL;

}

void thr_inc_odd(void* counter){
  int i=0;
  pthread_mutex_lock(&Mutex);
     if(Counter%2!=0 && Counter<20){
     Counter++;
      /**while(i<=20){
          counter=counter + i;
          i++;
       }*/
   }
   pthread_mutex_unlock(&Mutex);

   printf("[O] Counter = %d\n",Counter);

   return NULL;

}


int main()
{
   pthread_t tid, tid1;
   pthread_mutex_init(&Mutex,NULL);
   int i = 0;
   
   while(i<20){
      pthread_create(&tid, NULL, trr_inc_even , NULL);

      pthread_create(&tid1, NULL, thr_inc_odd, NULL);
      i++;
   }
     
   
   pthread_join(tid, NULL);
   pthread_join(tid1, NULL);

   printf("Finished: Counter=%d\n",Counter);
   return 0;
}
