#include "philo.h"


int main(int argc, char ** argv)
{
    if(validate_args(argc,argv)!=0)
    {
        print_usage();
        return (WRONG_INPUT);
    }       

    if(philosophers(argc,argv)!=0)
    {
        return(MALLOC_ERROR);
    }
    return(0);
}