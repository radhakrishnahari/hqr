


testing_pivgen : 
	gcc -Iinclude/ src/* testings/testing_pivgen.c -lm

testing_treewalk : 
	gcc -Iinclude/ src/* testings/testing_treewalk.c -lm

clean :
	rm testing_pivgen testing_treewalk src/*~ testings/*~ include/*~
