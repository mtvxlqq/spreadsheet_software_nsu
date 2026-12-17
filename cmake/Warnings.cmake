# Строгие предупреждения включаем для своего кода; сторонние библиотеки собираются со своими настройками.
function(ss_set_warnings target)
    target_compile_options(${target} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Werror
    )
endfunction()
