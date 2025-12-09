# FotoZicht

Photo viewer with Exiv2 metadata for the identification of the persons on the photo.

This is an example of the metadata:

~~~~
Xmp.exif.MakerNote
   XmpText   178
   {
      "persons":
      [
         {
            "id":"BM765",
            "name":"Jan Jansen",
            "x":0.3075,
            "y":0.18625,
            "r":0.17000000000000004
         },
         {
            "id":"BM766",
            "name":"Frank Fransen",
            "x":0.645,
            "y":0.28875,
            "r":0.19000000000000006
         }
      ]
   }
~~~~

These are the fields for every person:

* `id`: the id of the person in the genealogy database 
* `name`: the name of the person
* `x`: the x coordinate of the center point of the shown circle
* `y`: the y coordinate of the center point of the shown circle
* `r`: radius of the center point of the shown circle

With this metadata for each person the tool is capable of
showing a circle as the mouse hovers above the head of the person.


