set(TESTNAME singletonownership)

set(SRC
    ut_${TESTNAME}.cpp
    ut_${TESTNAME}.h
)

add_executable(ut_${TESTNAME} ${SRC})

target_link_libraries(ut_${TESTNAME}
    Qt6::Core
    Qt6::Test
    Qt6::Qml)

add_test(ut_${TESTNAME} ut_${TESTNAME})
