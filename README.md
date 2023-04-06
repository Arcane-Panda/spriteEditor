# How to use:

* Run the program. A small message box should appear. Select one of the provided canvas sizes and click "OK". 

* The full CatDog sprite editor window should now appear. You may now draw on the canvas by clicking or dragging the mouse across it.

* For drawing tools, this sprite editor offers buttons at the top of the UI: a brush, an eraser, and a mirror pen. You can also change the drawing color with the "Change Color" button which opens a dialog box to select a color.

* For creating multiple frames, there are three buttons on the left side of the UI: "Add Frame", "Remove Frame", and "Duplicate Frame". 
  * The "Add Frame" button will add a blank frame after the currently displayed frame. 
  * The "Remove Frame" button will remove the currently displayed frame – unless it's the first frame in which case the frame will simply be cleared.
  * The "Duplicate Frame" button will duplicate the currently displayed frame into an identical looking new frame right after the current frame.
      
* A preview window in the top right of the UI will automatically rotate through the sequence of frames, and the play speed can be changed by the slider just below it. 
      
* For help with animation, there are checkboxes on the right side of the UI: "Preview Actual Size", "Preview On Canvas", and "Onion Frames!".
  * The "Preview Actual Size" checkbox allows for the preview window to display the pixel-accurate size of the drawn sprite frames. For example, an 8x8
      sprite would appear very tiny in the preview window, and a 64x64 sprite would appear a bit larger. 
  * The "Preview On Canvas" checkbox allows for the sprite to be displayed in jumbo size, right on the canvas itself. Because the canvas becomes an
      animation preview, when this checkbox is checked, functions like drawing, frame editing, and onion frames are all disabled. These functions go right
      back to normal when the checkbox is unchecked. 
   * The "Onion Frames" button allows the previous frame to be shown faintly under the current frame. If there is no previous frame, then no onion
      frames will show. Also, it's important to note that onion frames will only show when its pixels are not drawn over by the current frame. This is
      intentiional so that the current frame's colors are not tainted by onion frames underneath.

* To save a project, click on the "File" menu in the top left. Click "Save", specify a name and location, and then click save. This will save a ".ssp" file to your system. Note: To save, you may have to authorize the application to access your file system folders. 
* To load a project, click on the "File" menu in the top left. Click "Open", and open your file in your file system. The file must *end* in the extention ".ssp". If the file is valid, it should open in the application window. 



# Extra Features:

* Color Selector
* Mirror Pen
* Onion Frames
* Duplication of frames
* Previewing animations on the canvas
* Logo import
