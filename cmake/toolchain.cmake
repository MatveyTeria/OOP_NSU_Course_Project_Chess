
# Каталог временных файлов проекта
set(PROJECT_TMP_DIR "${CMAKE_CURRENT_LIST_DIR}/../tmp")

file(MAKE_DIRECTORY "${PROJECT_TMP_DIR}")

# Приводим путь к абсолютному
get_filename_component(
    PROJECT_TMP_DIR
    "${PROJECT_TMP_DIR}"
    ABSOLUTE
)

# Устанавливаем переменные окружения
set(ENV{TMPDIR} "${PROJECT_TMP_DIR}")
set(ENV{TMP} "${PROJECT_TMP_DIR}")
set(ENV{TEMP} "${PROJECT_TMP_DIR}")

# Заставляем CMake использовать заданное окружение
set(CMAKE_CXX_COMPILER_LAUNCHER
    "${CMAKE_COMMAND};-E;env;TMPDIR=${PROJECT_TMP_DIR};TMP=${PROJECT_TMP_DIR};TEMP=${PROJECT_TMP_DIR}"
    CACHE STRING "" FORCE
)
