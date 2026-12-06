if(CONFIG_SENSOR_BQ769X0)
	zephyr_include_directories(include)
endif()
add_subdirectory_ifdef(CONFIG_SENSOR drivers)
