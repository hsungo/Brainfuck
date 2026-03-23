var = ./bf.exe asset/

build:
	gcc -o bf brainfuck.c
clean:
	rm *.exe

hw:
	$(var)helloworld.bf
rot:
	$(var)rot13.bf
ttt:
	$(var)tictoctoe.bf
xmt:
	$(var)xmastree.bf
sqr:
	$(var)squares.bf
