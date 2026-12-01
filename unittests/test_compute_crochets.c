#include <OpMaths.h>
#include <stdio.h>
#include <stdlib.h>
#include <String.h>
#include <string.h>
#include <log.h>

#define D1 42.0
#define D11 42.5
#define D2 3.0
#define D21 4.3

#define S1 "foo"
#define S11 "g"
#define S12 "b"
#define S2 "bar"
#define S21 "bu"

int copy_1_index_inside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    double d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLE);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_set_double(&v1, D1);

    OpVariable_set_double(&v2, 0.0);


    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from DOUBLE should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_inside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLE);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_set_double(&v1, D1);

    OpVariable_append_double(&v2, D2);
    OpVariable_append_double(&v2, D1);
    OpVariable_append_double(&v2, D11);

    if(compute_crochets(&res, &v1, &v2, &err) != -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 2 index inside from DOUBLE should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_1_index_inside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    double d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_set_double(&v2, 1.0);

    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from DOUBLES should work");
    }
    d = OpVariable_get_double(&res);
    if(double_eq(d, D2) != 1)    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from DOUBLES, bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_inside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_append_double(&v2, 1.0);
    OpVariable_append_double(&v2, 0.0);

    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 2 index inside from DOUBLES should work");
    }
    d = OpVariable_get_doubles(&res);
    if(double_eq(d[0], D2) != 1)    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 2 index inside from DOUBLES, bad var content");
    }
    if(double_eq(d[1], D1) != 1)    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 2 index inside from DOUBLES, bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_1_index_outside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    double d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_set_double(&v2, 2.0);

    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index outside from DOUBLES should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_outside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_append_double(&v2, 1.0);
    OpVariable_append_double(&v2, 3.0);

    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 2 index outside from DOUBLES should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_1_index_inside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    const char *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRING);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_set_string(&v1, S11 S1);

    OpVariable_set_double(&v2, 0.0);


    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRING should work");
    }
    s = OpVariable_get_string(&res);
    if(strcmp(s, S11) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRING bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_inside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    const char *const *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRING);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_set_string(&v1, S11 S1 S12);

    OpVariable_append_double(&v2, 0.0);
    OpVariable_append_double(&v2, 4.0);


    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRING should work");
    }
    s = OpVariable_get_strings(&res);
    if(strcmp(s[0], S11) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRING bad var content");
    }
    s = OpVariable_get_strings(&res);
    if(strcmp(s[1], S12) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRING bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}



int copy_1_index_outside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    String_init(&err);

    OpVariable_set_type(&v1, STRING);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_set_string(&v1, S11 S1);

    OpVariable_set_double(&v2, 10.0);


    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index outside from STRING should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}


int copy_2_indexs_outside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);


    String_init(&err);

    OpVariable_set_type(&v1, STRING);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_set_string(&v1, S11 S1 S12);

    OpVariable_append_double(&v2, 0.0);
    OpVariable_append_double(&v2, 40.0);


    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index outside from STRING should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_1_index_inside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    const char *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_set_double(&v2, 1.0);


    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRINGS should work");
    }
    s = OpVariable_get_string(&res);
    if(strcmp(s, S2) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRINGS bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_inside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    const char *const *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);
    OpVariable_append_string(&v1, S11);
    OpVariable_append_string(&v1, S21);

    OpVariable_append_double(&v2, 1.0);
    OpVariable_append_double(&v2, 3.0);


    if(compute_crochets(&res, &v1, &v2, &err) == -1)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRINGS should work");
    }
    s = OpVariable_get_strings(&res);
    if(strcmp(s[0], S2) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRINGS bad var content");
    }
    if(strcmp(s[1], S21) != 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index inside from STRINGS bad var content");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_1_index_outside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_set_double(&v2, 4.0);


    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index outside from STRINGS should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int copy_2_indexs_outside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    OpVariable_init(&res);


    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);
    OpVariable_append_string(&v1, S11);
    OpVariable_append_string(&v1, S21);

    OpVariable_append_double(&v2, 1.0);
    OpVariable_append_double(&v2, 4.0);


    if(compute_crochets(&res, &v1, &v2, &err) == 0)
    {
    	ret = -1;
    	log_error("COMPUTE CROCHETS 1 index outside from STRINGS should not work");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);
    OpVariable_terminate(&res);

    return ret;
}

int main(int argc, char **argv)
{
    int ret = 0;
    ret = copy_1_index_inside_double();
    if(ret == 0)ret = copy_2_indexs_inside_double();
    if(ret == 0)ret = copy_1_index_inside_doubles();
    if(ret == 0)ret = copy_2_indexs_inside_doubles();
    if(ret == 0)ret = copy_1_index_outside_doubles();
    if(ret == 0)ret = copy_2_indexs_outside_doubles();

    if(ret == 0)ret = copy_1_index_inside_string();
    if(ret == 0)ret = copy_2_indexs_inside_string();
    if(ret == 0)ret = copy_1_index_outside_string();
    if(ret == 0)ret = copy_2_indexs_outside_string();
    if(ret == 0)ret = copy_1_index_inside_strings();
    if(ret == 0)ret = copy_2_indexs_inside_strings();
    if(ret == 0)ret = copy_1_index_outside_strings();
    if(ret == 0)ret = copy_2_indexs_outside_strings();
    if(ret == 0)
        exit(EXIT_SUCCESS);
    else
        exit(EXIT_FAILURE);
}
