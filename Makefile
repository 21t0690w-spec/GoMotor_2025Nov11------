CC = g++
INCDIR = ./SubFiles
LIBDIR = ./SubFiles -Wl,-rpath ./SubFiles
#CFLAGS = -O2 -pg -Wall -Wextra -Werror
CFLAGS = -O2 -W -Wextra -I$(INCDIR) -L$(LIBDIR)
LFLAGS = -lGL -lGLU -lX11 -lm -lpthread -lUnitreeMotorSDK_Linux64

SRCS = $(shell find ./ -name "*.cpp" -type f | xargs)
FILES = $(SRCS:.cpp=.o)

main : $(FILES)
	$(CC) -o $@ $(FILES) $(CFLAGS) $(LFLAGS)

program :
	@emacs -nw Makefile *.hpp *.cpp README.txt
#	@emacs --geometry=90x45+690+0 Makefile *.hpp *.cpp README.txt &

clean :
	@rm -f core.* main *~ *.o

del :
	@sudo rm -f core.* main *~ *.o *.dat *.jpg

$(FILES) : *.hpp
