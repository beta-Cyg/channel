set_languages("c++23")
set_toolchains("gcc-13")
-- set_policy("build.c++.modules",true)

target("test")
	add_files("test.cpp")
	set_kind("binary")

target("single_thread_test")
	add_files("single_thread_test.cpp")
	set_kind("binary")

target("atomic_test")
	add_files("atomic_test.cpp")
	set_kind("binary")

target("threadpool_test")
	add_files("threadpool_test.cpp")
	set_kind("binary")

target("mutex_test")
	add_files("mutex_test.cpp")
	set_kind("binary")

