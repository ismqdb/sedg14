cmake_minimum_required(VERSION 3.10.0)
project(sedg14 VERSION 0.1.0 LANGUAGES C)

include(CTest)
enable_testing()

add_executable(multi 
    multi.c
    "Snippets/00. includes/container/container.c"
    "Snippets/12. stack/stack_array.c"
)

add_executable(sedg14 main.c 
    "Snippets/00. includes/container/container.c"
    "Snippets/00. includes/vector/vector.c"

    "Snippets/00. includes/node dll/node_dll.c"
    "Snippets/00. includes/node/node.c"
    "Snippets/00. includes/tree node/tree_node.c"
    "Snippets/00. includes/parse tree/parse_tree.c"
    "Snippets/00. includes/mass suicide/mass_suicide.c"
    "Snippets/00. includes/postfix/postfix.c"
    "Snippets/00. includes/point/point.c"
    "Snippets/00. includes/vec4/vec4.c"

    "Snippets/00. includes/com/guid.c"
    "Snippets/00. includes/com/my_object.c"

    "Snippets/00. includes/recurrences/half_input.c"
    "Snippets/00. includes/recurrences/largest_log.c"

    "Snippets/01. gcd/gcd.c"
    "Snippets/03. fraction/fraction.c"
    "Snippets/04. convert/convert.c"
    "Snippets/05. binary/binary.c"
    "Snippets/06. greatest ints/greatest_ints.c"
    "Snippets/08. sieve/sieve.c"

    "Snippets/09. list/list.c"
    "Snippets/09. list/list_dl.c"

    "Snippets/10. parray/parray.c"

    "Snippets/12. stack/stack_ll.c"
    "Snippets/12. stack/stack_array.c"
    "Snippets/12. stack/stack_pa.c"

    "Snippets/13. queue/queue_array.c"
    "Snippets/13. queue/queue_ll.c"

    "Snippets/14. 2d/2d.c"
    "Snippets/18. tree traversal/tree_traversal.c"
    "Snippets/19. fibonacci/fibonacci.c"
    "Snippets/20. ruler/ruler.c"
    "Snippets/21. fractal/fractal.c"

    "Snippets/22. recursion removal/pre_order_rr.c"
    "Snippets/22. recursion removal/in_order_rr.c"
    "Snippets/22. recursion removal/post_order_rr.c"

    "Snippets/23. sort/sort.c"
    "Snippets/23. sort/sort3.c"
    "Snippets/23. sort/sort4.c"
    "Snippets/23. sort/ins_sort.c"
    "Snippets/23. sort/d_count.c"
    "Snippets/23. sort/shell_sort.c"
    "Snippets/23. sort/q_sort.c"
)

target_link_libraries(sedg14 m) # Link libmath