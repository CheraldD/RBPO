.PHONY: all clean debug debug_dyn release
SAN_FLAGS=-fsanitize=undefined
GPP=g++
CL=clang++
all: debug

release: longnums

debug: longnums longnums-dbg longnums-dbg-clang

debug_dyn: dyn_test dyn_test-dbg dyn_test__dbg_clang

dyn_test: unit_test.cpp superlong.h
	$(GPP) for_dynamic_testing.cpp -g -O0 --debug -Wall -std=c++11 -o dyn_test
dyn_test-dbg:
	$(GPP) for_dynamic_testing.cpp $(SAN_FLAGS) -g -O0 --debug -Wall -std=c++11 -o dyn_test_dbg
dyn_test__dbg_clang:
	$(CL) for_dynamic_testing.cpp $(SAN_FLAGS) -g -O0 --debug -Wall -std=c++11 -o dyn_test_dbg_clang

longnums: unit_test.cpp superlong.h
	$(GPP) unit_test.cpp -g -O0 --debug -Wall -std=c++11 -o longnums

longnums-dbg:  unit_test.cpp superlong.h
	$(GPP) unit_test.cpp $(SAN_FLAGS) -g -O0 --debug -Wall -std=c++11 -o longnums-dbg
longnums-dbg-clang:  unit_test.cpp superlong.h
	$(CL) unit_test.cpp $(SAN_FLAGS) -g -O0 --debug -Wall -std=c++11 -o longnums-dbg-clang
	
clean:
	rm -f longnums longnums-dbg longnums-dbg-clang dyn_test dyn_test_dbg dyn_test_dbg_clang
	 