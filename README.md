# TODO
A (really) simple todo list where you can _add to_ and _remove from_ (and edit) the list.
Made this basically because I suck at writing emacs lisp to tolerate org-agenda so I'm making my own one without checking out any other options!

## Some basic usage instructions

Basically, use **q** and **ENTER** and **j/k** or the arrow keys to navigate around the menu. When it comes to writing new todos (there's a menu option for that)
you will be able to use these same controls (and also **TAB**) to do that.

<img width="576" height="312" alt="image" src="https://github.com/user-attachments/assets/f2c212a0-06b4-4a1a-9103-29ab3ec8b324" />

When you start it up, you will be greeted with a menu, where you can "Create TODO", "List TODOs" and "Quit". Quit does what you expect it to.

- When pressing **ENTER** on _Create TODO_ you will be greeted with a screen for the name, urgency and a confirm button. 
- Type in the name and press **ENTER**.
- Press **ENTER** again and use **j/k** to choose the urgency you want and then **ENTER** again to select it.
- Press **ENTER** once more to confirm

<img width="576" height="312" alt="image" src="https://github.com/user-attachments/assets/dcbfa629-40b2-4bcd-95c1-914584ab6033" />

_Urgency_ dictates how high up it'll be on the list. 1 being the least urgent.

- You can use **j/k** when not typing in the name box or choosing in the choosing box (**ENTER** or **ESC** to get out of those modes) to go back and forth between options

- **q** or **ESC** to get back to the main menu and _in_ the main menu only **q** to quit.


Pressing "List TODOs" will bring up a list of todos. To exit it's the same as above. 

<img width="607" height="281" alt="image" src="https://github.com/user-attachments/assets/8c52ca61-c293-41ab-a799-e6ffa9e06fae" />

To remove a todo, simply press backspace on the selected todo (**j/k** to move focus).
To edit one, press enter on the selected todo.

_That's about it_

Make sure not to delete the `todo.json` file that will appear in the same directory as the executable. That's what holding all your todos. So it's quite important. 

# Installation
_This will only work with linux_

-    Press on the **todo** file in the releases. It should go to your `~/Downloads` folder.
-    Open the terminal
-    Then you can run `cd ~/Downloads/` To get into the downloads
-    Run `chmod +x todo`

**BEFORE STARTING IT** make sure to create a **todo.json** file in the same directory as the executable and put empty square brackets inside. _[]_ or else it'll crash before starting.

You can now run it with `./todo`

Press **q**  to exit.
