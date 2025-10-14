cppcheck --std=c++14 --enable=warning --xml usb-auth 2> report1.xml
cppcheck-htmlreport --file=report1.xml --report-dir report
