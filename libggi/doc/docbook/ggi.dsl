<!DOCTYPE style-sheet PUBLIC "-//James Clark//DTD DSSSL Style Sheet//EN" [
<!ENTITY dbstyle PUBLIC "-//Norman Walsh//DOCUMENT DocBook HTML Stylesheet//EN" CDATA DSSSL>
]>

<!-- stolen from Brian Julin's GGPG stylesheet -->

<style-sheet>
<style-specification use="docbook">
<style-specification-body>

(define %use-id-as-filename%
  ;; Use ID attributes as name for component HTML files?
  #t)

(define %html-ext%
  ".html")

(define ($mycomment-seq$)
    (make element gi: "I"
	  attributes: '(("CLASS" "COMMENT"))
	  (make sequence
		(literal "Comment: ")
		(process-children))))

(element comment ($mycomment-seq$))


</style-specification-body>
</style-specification>
<external-specification id="docbook" document="dbstyle">
</style-sheet>
