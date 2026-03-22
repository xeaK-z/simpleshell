Below are the internal commands supported in simpleshell with alongside their description on how to use them.

           Commands          -  Description

           cd <arg>          - Changes the current directory. It would change into the directory if given an argument. 
                               This only works if the argument is a valid name of a directory. If an argument is not 
                               given, it would display the path of the current directory on screen.

           clr               - Clears the screen.

           dir <arg>         - List the contents of directory. If given a valid argument i.e. valid name of a directory,  
                               it would list the contents of that directory. If an argument is not present, display
                               the current working directory file contents.

           environ           - List all the environment strings.

echo <arg1> <arg2> <arg3> .. - Displays any given text which are given as arguments on screen.

           help              - Displays user manual on screen. 

           pause             - Pauses operation of the shell until the 'Enter' key is pressed.

           quit              - Quit the shell.


-------------------------------------------------------------------------------------------------------------------------------
           
         I/O Redirection   -
           
           
           Redirection       
            Operators       

          <cmd> <  <arg>     - Input redirection operator. Arg takes in a valid file. This operator takes the file
                               given where the command would read input from.


          <cmd> >  <arg>     - Output redirection operator. Arg takes in a file name. This operator redirects the  
                               output of the command to the file given. This results in rewriting the entire file.
                               If the file does not exist it would create the file.

          <cmd> >> <arg>     - Append redirection operator. Arg takes in a file name. This operator redirects the 
                               output of the command to the file given. This results in appending the output of the
                               command to the end of the file. If the file does not exist it would create the file.
                               
-------------------------------------------------------------------------------------------------------------------------------
           
           Foreground /
           Background
           execution


           Foreground        - Runs a command and occupies the user screen/session until completion of the command. 
             <cmd>             By default all commands run in foreground execution unless specified.

           Background        - Runs a command in the background by putting "&" at the end of the command line. 
             <cmd> &           It does not occupy the user screen/session. 

-------------------------------------------------------------------------------------------------------------------------------

           Environment 
            Variables

             SHELL           - Contains the full path to the executable shell.
              
             PWD             - Contains the current working directory.


           