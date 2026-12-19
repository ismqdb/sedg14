/* ******************************************************************************** */

#define error_abort(code,text) do { \
    fprintf (stderr, "%s at \"%s\":%d: %s\n", \
        text, __FILE__, __LINE__, strerror (code)); \
    abort (); \
    } while (0)

/* ******************************************************************************** */

#define errno_abort(text) do { \
    fprintf (stderr, "%s at \"%s\":%d: %s\n", \
        text, __FILE__, __LINE__, strerror (errno)); \
    abort (); \
    } while (0)

/* ******************************************************************************** */

#define running_time(function, result) do { \
    clock_t t; \
    double sec;\
    \
    t = clock(); \
    \
    function; \
    sec = ((double)(clock() - t)) / CLOCKS_PER_SEC; \
    result = sec; \
    } \
    while(0)

/* ******************************************************************************** */