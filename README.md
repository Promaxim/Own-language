# Terminal for cross platform development

> [!IMPORTANT]
> If using Windows, remember to have all the files of `example/windows` folder in the same folder.

## Build & Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com/Promaxim/Own-language.git
   cd Own-language/terminal
   ```

2. **Build with .sh:**
   ```bash
    ./build.sh
   ```

3. **Run the terminal:**
   ```bash
   ../examples/linux/app-linux
   ```

## Terminal commands

There are some terminal commands you should know. For now it has less i will keep adding it. This is my termianl so it contains command that are beginner friendly. Here are some of it:
1. `clear`: It clears your screen.
2. `show <destination>`: shows all files and folders of that destination(you can leave destination blank if want to see files of same directory).
3. `sel <destination>`: gets you to an destinated folder. No destination mean home directory.
4. `exit`: exits terminal.
5. `del <destination>`: delete the file or folder. Complete wipes out folder too.
6. `pwd`: shows your current working directory.
7. `makefile <destination/name>`: create a file in given directory or destination given. It only take directories from the folder you are in. for eg, typing `/home/home/makefile.txt` will result in error if you are at `/home`.
8. `makefolder <destination/name>`: creates a folder in given directory or destination given. It only take directories from the folder you are in. Rember it can create multiple folders at one. for eg, command `hi/hello/howareyou` will create all these three directories.
9. `read <destination>`: reads a file and tell what's inside it.
10. `help`: shows all commands to the terminal.

This is pretty much it for now but i will add more things later as we proceed.

## Terminal shortcuts

I have added some shortcuts that one can use to speed up his work more will be added as we proceed:
1. `ctrl + c`: it clears the line you are currently typing.
2. `upper arrow(↑) / lower arrow(↓)`: shows previously used command. It does not show commands that were used before running the current instance of terminal.

And that's it for now.
