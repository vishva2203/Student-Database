stud:main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c
	cc main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c -o stud
clean:
	rm -f stud *.o
