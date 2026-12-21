set(input "${CMAKE_CURRENT_BINARY_DIR}/ConsoleSession.txt")
file(WRITE "${input}" [=[
login anna anna
invite 1 boris@gmail.com
logout
login boris boris
accept 1
chat 1
post 1 Первое
post 1 Второе
chat 1
logout
login anna anna
chat 1
]=])
execute_process(COMMAND "${PROGRAM}" INPUT_FILE "${input}" OUTPUT_VARIABLE output RESULT_VARIABLE status)
if(NOT status EQUAL 0)
    message(FATAL_ERROR "${status}\n${output}")
endif()
foreach(expected IN ITEMS
        "Приглашение принято\nВ обсуждении пока нет сообщений"
        "Борис: Первое\nБорис: Второе"
        "Ошибка: Имениннику недоступен чат собственного праздника")
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Ожидалось «${expected}»\n${output}")
    endif()
endforeach()
