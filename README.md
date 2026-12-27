# TODO
A (really) simple todo list where you can _add to_ and _remove from_ (and edit) the list.
Made this basically because I suck at writing emacs lisp to tolerate org-agenda so I'm making my own one without checking out any other options!

## Some basic usage instructions
Basically, use **q** and **ENTER** and **j/k** or the arrow keys to navigate around the menu. When it comes to writing new todos (there's a menu option for that)
you will be able to use these same controls (and also **TAB**) to do that.

When you start it up, you will be greeted with a menu, where you can "Create TODO", "List TODOs" and "Quit". Quit does what you expect it to.

- When pressing **ENTER** on _Create TODO_ you will be greeted with a screen for the name, urgency and a confirm button. 
- Type in the name and press **ENTER**.
- Press **ENTER** again and use **j/k** to choose the urgency you want and then **ENTER** again to select it.
- Press **ENTER** once more to confirm

- You can use **j/k** when not typing in the name box or choosing in the choosing box (**ENTER** or **ESC** to get out of those modes) to go back and forth between options

- **q** or **ESC** to get back to the main menu and _in_ the main menu only **q** to quit.

Pressing "List TODOs" will bring up a list of todos. To exit it's the same as above. 
To remove a todo, simply press backspace on the selected todo (**j/k** to move focus).
To edit one, press enter on the selected todo.

_That's about it_

Make sure not to delete the `todo.json` file that will appear in the same directory as the executable. That's what holding all your todos. So it's quite important. 

## Installation

