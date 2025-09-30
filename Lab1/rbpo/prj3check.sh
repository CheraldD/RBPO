cppcheck --std=c++14 --enable=warning --check-level=exhaustive --xml prj3 2> report3.xml
cppcheck-htmlreport --file=report3.xml --report-dir reports/prj3
