#include "memory.h"
#include "processor.h"
#include "compiler.h"


int main(){

        compile();
        initialize();
        reset();

        while(!end_of_simulation){

            fetch();
            decode();
            execute();
            
        }


        finalize();
        

    return 0;
}