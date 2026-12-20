cmake_minimum_required(VERSION 3.10.0)
project(sedg14 VERSION 0.1.0 LANGUAGES C)

include(CTest)
enable_testing()

add_executable(multi 
    multi.c
    "Snippets/00. includes/container/container.c"
    "Snippets/12. stack/12. stack_array.c"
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

    "Snippets/01. gcd/01. gcd.c"
    "Snippets/03. fraction/03. fraction.c"
    "Snippets/04. convert/04. convert.c"
    "Snippets/05. binary/05. binary.c"
    "Snippets/06. greatest ints/06. greatest_ints.c"
    "Snippets/08. sieve/08. sieve.c"

    "Snippets/09. list/09. list.c"
    "Snippets/09. list/09. list_dl.c"

    "Snippets/10. parray/10. parray.c"

    "Snippets/12. stack/12. stack_ll.c"
    "Snippets/12. stack/12. stack_array.c"
    "Snippets/12. stack/12. stack_pa.c"

    "Snippets/13. queue/13. queue_array.c"
    "Snippets/13. queue/13. queue_ll.c"

    "Snippets/14. 2d/14. 2d.c"
    "Snippets/18. tree traversal/18. tree_traversal.c"
    "Snippets/19. fibonacci/19. fibonacci.c"
    "Snippets/20. ruler/20. ruler.c"
    "Snippets/21. fractal/21. fractal.c"

    "Snippets/22. recursion removal/22. pre_order_rr.c"
    "Snippets/22. recursion removal/22. in_order_rr.c"
    "Snippets/22. recursion removal/22. post_order_rr.c"

    "Snippets/23. sort/23. sort.c"
    "Snippets/23. sort/23. sort3.c"
    "Snippets/23. sort/23. sort4.c"
    "Snippets/23. sort/23. ins_sort.c"
    "Snippets/23. sort/23. d_count.c"
    "Snippets/23. sort/23. shell_sort.c"
    "Snippets/23. sort/23. q_sort.c"
)

target_link_libraries(sedg14 m) # Link libmath