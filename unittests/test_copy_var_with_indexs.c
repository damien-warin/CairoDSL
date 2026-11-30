#include <OpMaths.h>
#include <stdio.h>
#include <stdlib.h>
#include <String.h>
#include <string.h>

#define D1 42.0
#define D11 42.5
#define D2 3.0
#define D21 4.3

#define S1 "foo"
#define S11 "ga"
#define S2 "bar"
#define S21 "bu"

int copy_1_index_inside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_set_double(&v2, D11);

    indexs[0] = 1;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLE should work\n");
    }
    d = OpVariable_get_doubles(&v1);
    if(double_eq(d[0], D1) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLE, bad var content\n");
    }
    if(double_eq(d[1], D11) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLE, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_inside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);
    OpVariable_append_double(&v1, D1);

    OpVariable_set_double(&v2, D11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLE should work\n");
    }
    d = OpVariable_get_doubles(&v1);
    if(double_eq(d[0], D1) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLE, bad var content\n");
    }
    if(double_eq(d[1], D11) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLE, bad var content\n");
    }
    if(double_eq(d[2], D11) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLE, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}



int copy_1_index_outside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];


    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_set_double(&v2, D11);

    indexs[0] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index outside from DOUBLE should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}


int copy_2_indexs_outside_double()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];


    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLE);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_set_double(&v2, D11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index outside from DOUBLE should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_1_index_inside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_append_double(&v2, D11);
    OpVariable_append_double(&v2, D21);

    indexs[0] = 1;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLES should work\n");
    }
    d = OpVariable_get_doubles(&v1);
    if(double_eq(d[0], D1) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLES, bad var content\n");
    }
    if(double_eq(d[1], D11) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from DOUBLES, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_inside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];

    double *d;

    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);
    OpVariable_append_double(&v1, D1);

    OpVariable_append_double(&v2, D11);
    OpVariable_append_double(&v2, D21);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLES should work\n");
    }
    d = OpVariable_get_doubles(&v1);
    if(double_eq(d[0], D1) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLES, bad var content\n");
    }
    if(double_eq(d[1], D11) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLES, bad var content\n");
    }
    if(double_eq(d[2], D21) != 1)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from DOUBLES, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_1_index_outside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];


    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_append_double(&v2, D11);

    indexs[0] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index outside from DOUBLES should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_outside_doubles()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];


    String_init(&err);

    OpVariable_set_type(&v1, DOUBLES);
    OpVariable_set_type(&v2, DOUBLES);

    OpVariable_append_double(&v1, D1);
    OpVariable_append_double(&v1, D2);

    OpVariable_append_double(&v2, D11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index outside from DOUBLES should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_1_index_inside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];

    const char *const*s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRING);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_set_string(&v2, S11);

    indexs[0] = 1;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRING should work\n");
    }
    s = OpVariable_get_strings(&v1);
    if(strcmp(s[0], S1) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRING, bad var content\n");
    }
    if(strcmp(s[1], S11) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRING, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_inside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];

    const char *const*s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRING);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);
    OpVariable_append_string(&v1, S21);

    OpVariable_set_string(&v2, S11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRING should work\n");
    }
    s = OpVariable_get_strings(&v1);
    if(strcmp(s[0], S1) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRING, bad var content\n");
    }
    if(strcmp(s[1], S11) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRING, bad var content\n");
    }
    if(strcmp(s[2], S11) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRING, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}



int copy_1_index_outside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];


    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRING);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_set_string(&v2, S11);

    indexs[0] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index outside from STRING should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}


int copy_2_indexs_outside_string()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];


    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRING);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_set_string(&v2, S11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index outside from STRING should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_1_index_inside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];

    const char * const *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRINGS);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_append_string(&v2, S11);
    OpVariable_append_string(&v2, S21);

    indexs[0] = 1;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRINGS should work\n");
    }
    s = OpVariable_get_strings(&v1);
    if(strcmp(s[0], S1) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRINGS, bad var content\n");
    }
    if(strcmp(s[1], S11) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index inside from STRINGS, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_inside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];

    const char * const *s;

    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRINGS);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);
    OpVariable_append_string(&v1, S1);

    OpVariable_append_string(&v2, S11);
    OpVariable_append_string(&v2, S21);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == -1)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRINGS should work\n");
    }
    s = OpVariable_get_strings(&v1);
    if(strcmp(s[0], S1) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRINGS, bad var content\n");
    }
    if(strcmp(s[1], S11) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRINGS, bad var content\n");
    }
    if(strcmp(s[2], S21) != 0)    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index inside from STRINGS, bad var content\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_1_index_outside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[1];


    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRINGS);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_append_string(&v2, S11);

    indexs[0] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 1, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 1 index outside from STRINGS should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int copy_2_indexs_outside_strings()
{
    int ret = 0;
    OpVariable v1, v2, res;
    String err;
    OpVariable_init(&v1);
    OpVariable_init(&v2);
    size_t indexs[2];


    String_init(&err);

    OpVariable_set_type(&v1, STRINGS);
    OpVariable_set_type(&v2, STRINGS);

    OpVariable_append_string(&v1, S1);
    OpVariable_append_string(&v1, S2);

    OpVariable_append_string(&v2, S11);

    indexs[0] = 1;
    indexs[1] = 2;

    if(OpVariable_copy_with_indexs(&v1, &v2, indexs, 2, &err) == 0)
    {
    	ret = -1;
    	fprintf(stderr, "VAR COPY WITH INDEXS 2 index outside from STRINGS should not work\n");
    }

    String_finalize(&err);

    OpVariable_terminate(&v1);
    OpVariable_terminate(&v2);

    return ret;
}

int main(int argc, char **argv)
{
    int ret = 0;
    ret = copy_1_index_inside_double();
    if(ret == 0)ret = copy_2_indexs_inside_double();
    if(ret == 0)ret = copy_1_index_outside_double();
    if(ret == 0)ret = copy_2_indexs_outside_double();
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
