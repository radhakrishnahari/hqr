#!/bin/bash

# Performs an analysis of HQR source code:
# - we consider to be in HQR's source code root
# - we consider having the coverage file hqr.lcov in the root directory
# - we consider having cppcheck, rats, sonar-scanner programs available in the environment

# List source files:
rm -f filelist.txt
git ls-files | grep "\.[ch]$" > filelist.txt

# Undefine this because not relevant in our configuration
export UNDEFINITIONS="-UWIN32 -UWIN64 -U_MSC_EXTENSIONS -U_MSC_VER -U__SUNPRO_C -U__SUNPRO_CC -U__sun -Usun -U__cplusplus"

# Generate coverage analysis report
lcov_cobertura.py hqr.lcov --output hqr-coverage.xml

# to get it displayed and captured by gitlab to expose the badge on the main page
gcovr -r build

# run cppcheck analysis
cppcheck -v -f --language=c --platform=unix64 --enable=all --xml --xml-version=2 --suppress=missingIncludeSystem ${UNDEFINITIONS} --file-list=./filelist.txt 2> hqr-cppcheck.xml

# run rats analysis
rats -w 3 --xml  `cat filelist.txt` > hqr-rats.xml

# create the sonarqube config file
cat > sonar-project.properties << EOF
sonar.host.url=https://hpclib-sed.bordeaux.inria.fr/sonarqube-dev
sonar.links.homepage=https://gitlab.inria.fr/solverstack/hqr
sonar.links.ci=https://gitlab.inria.fr/solverstack/hqr/pipelines
sonar.links.scm=https://gitlab.inria.fr/solverstack/hqr/
sonar.projectKey=hqr
sonar.projectName=hqr
sonar.projectDescription=Library for hierarchical QR/LQ reduction trees
sonar.projectVersion=master
sonar.language=c++
sonar.sources=include, src, testings
sonar.inclusions=`cat filelist.txt | xargs echo | sed 's/ /, /g'`
sonar.sourceEncoding=UTF-8
sonar.cxx.compiler.charset=UTF-8
sonar.cxx.compiler.parser=GCC
sonar.cxx.compiler.regex=^(.*):(\\d+):\\d+: warning: (.*)\\[(.*)\\]$
sonar.cxx.compiler.reportPath=hqr-build.log
sonar.cxx.coverage.reportPath=hqr-coverage.xml
sonar.cxx.cppcheck.reportPath=hqr-cppcheck.xml
sonar.cxx.rats.reportPath=hqr-rats.xml
EOF

# run sonar analysis + publish on sonarqube-dev
sonar-scanner -X -Dsonar.login=077ef775a8b4fe9ba722497ef0511ca6dcfb3fcd > sonar.log
