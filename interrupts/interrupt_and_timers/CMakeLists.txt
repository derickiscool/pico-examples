add_executable(interrupts_and_timers interrupts_and_timers.c functions.c)

# pull in common dependencies
target_link_libraries(interrupts_and_timers pico_stdlib)


# create map/bin/hex file etc.
pico_add_extra_outputs(interrupts_and_timers)

# add url via pico_set_program_url
example_auto_set_url(interrupts_and_timers)