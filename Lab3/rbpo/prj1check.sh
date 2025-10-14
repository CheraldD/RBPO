cppcheck --std=c++14 --enable=warning --xml prj1 2> report1.xml
cppcheck-htmlreport --file=report1.xml --report-dir reports/prj1
