# CairoDSL – Reference Manual

## Chapter 1: Directives, Control Structures, and Blocks

### 1.1 Preprocessor Directives and Prerunning

These directives configure the rendering environment or import external files before drawing execution begins.

* `#include "file.cairo";`: Includes and parses an external source file.
* `#setoutputsize(width, height);`: Sets the output canvas size in pixels (`1024 × 768` by default).
* `#setpngoutput();` / `#setsvgoutput();`: Enable export in PNG or SVG format, respectively. By default, SVG format is used outside the SDL2 environment.
* `#initmessage("Text", expression);`: Displays an initialization message during the prerunning phase.
* `#randinit(seed);` / `#randinit();`: Initializes the pseudo-random number generator. With an explicit seed, it allows reproducing a given sequence. Without arguments, the seed is built from the system time and process PID.

**General Rules:**

* All directives starting with `#` must begin at the start of a line and end with a semicolon.
* Except for `#include`, which is processed during program parsing, directives are handled during the prerunning phase.
* Multiple `#setoutputsize` directives may be used: only the last value defined before Cairo initialization is retained.

### 1.2 Control Structures (Conditions and Loops)

The language provides several conditional and iterative structures to control code execution:

* `if (cond) { ... } else { ... }`: Executes blocks conditionally. The evaluated expression must return a number (`double`): `0` is false and any other value is true.
* `for (i = [start:end:step]) { ... }`: Iterative loop for traversing a numeric range with an optional step.
* `foreach (item in array) { ... }`: Iterates over the elements of an array.
* `while (cond) { ... }`: Repeats a block of statements as long as a condition holds true.
* `break;` and `continue;`: Loop exit and skip statements.

Curly braces may be omitted when a control structure contains only a single statement. This applies to `if`, `for`, `foreach`, and `while`.

### 1.3 Block Concepts (`{ ... }`)

The language distinguishes two types of statement blocks:

1. **Standard blocks**: Regular sets of statements used notably within control structures.
2. **CanvaBlocks**: Blocks that automatically save the graphics context state (`save()`) before execution and restore it (`restore()`) upon exit.

Certain `CanvaBlocks` also feature an **auto-draw** mechanism. This is enabled in two situations:

* Blocks associated with the statements `color`, `setlinewidth`, `setlinejoin`, `setlinecap`, `setfont`, `setfontsize`, and `setdash`.
* The main program itself, which acts as a global `CanvaBlock`.

Auto-draw allows writing:

```cairo
rectangle(10, 10, 100, 100);
```

without an explicit rendering command.

This mechanism triggers only when an active path remains available before entering the block and upon exiting the block.

The statements `translate`, `rotate`, `scale`, `skewX`/`Y`, and `applymatrix`, as well as `module` and `function` calls, also use `CanvaBlocks`, but **without auto-draw**.

When a `CanvaBlock` triggers auto-draw, it is executed right before saving (`save()`) and restoring (`restore()`) the graphics context. Automatic rendering operations therefore do not affect the graphics state preserved after closing the block, allowing path rendering settings to apply properly both before and inside the block.

### 1.4 Declaring and Calling Modules and Functions

Modules and functions structure code into reusable components. Their behavior is similar, but they serve different purposes: modules can handle child blocks, whereas functions compute and return a value.

#### Declaring and Calling a Module

```cairo
module ModuleName(arg1, arg2) {
    // Module statements
    children();
}

// Call without child block
ModuleName(val1, val2);

// Call with child block
ModuleName(val1, val2) {
    // Statements passed to children()
}
```

The `children()` function is used inside a module to execute the statement block passed during its call.

#### Declaring and Calling a Function

```cairo
function FunctionName(arg1, arg2) {
    // Function statements
    return arg1 + arg2;
}

// Call within an expression or assignment
result = FunctionName(val1, val2);
```

Functions return a value to the caller using the `return` statement, which takes an expression whose result becomes the returned value.

A `return` statement may appear in multiple places within a function body. When encountered, execution stops immediately and the value is returned to the caller. A `return` statement is mandatory as the final statement of a function body.

Unlike modules, functions cannot receive a child block and therefore do not support `children()`.

**General Rules:**

* A module must declare at least one parameter, even if unused in its body.
* A function must also declare at least one parameter, even if unused in its body.
* Local variables of a module or function are reset on each execution.
* Function calls must be embedded in an expression or assigned to a variable to use their return value.
* The placement of `children()` in the module body determines when the child block is executed.
* Nested declarations of modules and functions are not currently supported. However, module and function calls may be used inside child blocks passed to a module.

---

## Chapter 2: Paths and Geometry

This chapter details geometric drawing primitives and vector path management in the language.

### 2.1 Basic Geometric Shapes

The language provides several primitives for drawing simple geometric shapes directly.

Some functions accept individual scalar parameters or a numeric array grouping those parameters. The `polygon()` and `polyline()` functions only accept a coordinate array.

* `rectangle(x, y, w, h)` or `rectangle([params])`: Draws a rectangle starting at `(x, y)` with width `w` and height `h`.
* `arc(x, y, r, a1, a2)` or `arc([params])`: Draws a circular arc centered at `(x, y)` with radius `r`, between angles `a1` and `a2`.
* `arcneg(x, y, r, a1, a2)` or `arcneg([params])`: Draws a circular arc in the opposite direction of `arc()`.
* `curve(m1x, m1y, m2x, m2y, x, y)` or `curve([params])`: Draws a cubic Bézier curve with two control points and an end point.
* `polygon([params])`: Draws a closed polygon formed by a sequence of points provided as a coordinate array `(x1, y1, x2, y2, ...)`.
* `polyline([params])`: Draws an open polyline formed by a sequence of points provided as a coordinate array `(x1, y1, x2, y2, ...)`.

Angles used by `arc()` and `arcneg()` are expressed in radians. Their rotation direction directly follows Cairo conventions.

### 2.2 Path and Subpath Management

To build custom vector paths, the engine provides a set of path control commands:

* `moveto(x, y)`: Moves the starting point of the current path without drawing a line.
* `lineto(x, y)`: Draws a straight line segment from the current position to `(x, y)`.
* `newpath()`: Clears the current path and starts a new one.
* `newsubpath()`: Starts a new subpath without clearing existing path segments.
* `closepath()`: Closes the current subpath by connecting the end point back to the starting point.
* `getpathextents()`: Returns an array containing the bounding box of the path as `[x1, y1, x2, y2]`, corresponding to the coordinates of opposite corners of the rectangle.

### 2.3 Rendering Operations

Once a path is defined, various statements apply it to the canvas:

* `stroke()` / `strokepreserve()`: Draws the outline of the current path, consuming or preserving the path.
* `fill()` / `fillpreserve()`: Fills the interior of the current path, consuming or preserving the path.
* `clip()` / `clippreserve()` / `resetclip()`: Sets a clipping region (geometric mask) with or without preserving the path, or resets the clipping region.
* `setautofill()` / `setautostroke()` / `setautofillstroke()` / `setautostrokefill()`: Configures automatic rendering behavior for geometric shapes during auto-draw.

The `stroke()`, `fill()`, and `clip()` statements consume the current path after rendering. Their `preserve` variants keep the path intact.

The `setauto...()` functions take no parameters and set the order of operations during auto-draw:

* `setautofill()`: fill only.
* `setautostroke()`: stroke only.
* `setautofillstroke()`: fill then stroke.
* `setautostrokefill()`: stroke then fill.

---

## Chapter 3: Colors and Styles

This chapter covers configuring colors, background, line width, and graphic styles.

### 3.1 Color Management

Colors are handled using values between `0` and `255` for Red, Green, Blue, and Alpha (RGBA) components.

Color-setting statements accept three call forms:

* Individual parameters: `(r, g, b, a)`
* Array with alpha: `[r, g, b, a]`
* Array without alpha: `[r, g, b]`

When the alpha component is omitted, it defaults to `255` (full opacity).

* `color(r, g, b, a)`: Sets the current color for stroking and filling. Can be used standalone or as a statement block (`CanvaBlock`). This block supports auto-draw.
* `setbgcolor(r, g, b, a)`: Sets the canvas background color.
* `setautostrokecolor(r, g, b, a)`: Sets the color used for automatic strokes.
* `setautofillcolor(r, g, b, a)`: Sets the color used for automatic fills.
* `settextcolor(r, g, b, a)`: Sets the color used for text rendering. This color does not apply to `textpath()`, which builds a vector path.

`setautostrokecolor()` and `setautofillcolor()` act on CairoDSL's internal context rather than directly on the Cairo graphics context. They configure colors used during auto-draw without immediately altering the current graphics state.

### 3.2 Line Styles

* `setlinewidth(width)`: Sets line thickness.
* `setlinecap(cap)`: Sets the line cap style.
* `setlinejoin(join)`: Sets the line join style.
* `setdash(expression)` or `setdash(expression, offset)`: Sets a dash pattern for lines. The first argument is a numeric array alternating dash lengths and gap lengths. The optional second argument sets the pattern `offset`.

All of these statements can also be used as `CanvaBlocks` with auto-draw.

---

## Chapter 4: Transformations

Geometric transformations manipulate the canvas coordinate system to perform translations, rotations, scaling, or skewing.

### 4.1 Spatial and Matrix Transformations

Transformations can be used directly (followed by a semicolon) or associated with a statement block (`CanvaBlock`).

* `translate(x, y)`: Translates the coordinate origin along the X and Y axes.
* `rotate(angle)`: Rotates the coordinate system by the specified angle in radians.
* `scale(x, y)`: Scales along the X and Y axes.
* `applymatrix(m1, m2, m3, m4, m5, m6)`: Applies a custom six-parameter transformation matrix. Directly wraps Cairo's `cairo_apply_matrix`.
* `skewX(angle)` / `skewY(angle)`: Applies a skew transformation along the X or Y axis. Angle is expressed in radians.

### 4.2 Saving and Restoring State

* `save()`: Saves the current graphics context state.
* `restore()`: Restores the most recently saved state.

These two functions are direct wrappers around the corresponding Cairo functions, allowing explicit management of the graphics state stack independently of `CanvaBlocks`.

---

## Chapter 5: Text and Typography

This chapter describes font configuration, string rendering, and access to typographic metrics. CairoDSL relies directly on Cairo's text handling mechanisms.

### 5.1 Font Configuration

* `setfont("Family", "Slant", "Weight")`: Sets the font family, slant, and weight.
  * `Family`: Font family name, passed directly to Cairo.
  * `Slant`: Text slant. Recognized values: `"normal"`, `"italic"`, or `"oblique"`.
  * `Weight`: Text weight. Recognized values: `"normal"` or `"bold"`.

Comparisons for slant and weight parameters are case-insensitive. Any unrecognized value defaults to normal slant or normal weight accordingly.

* `setfontsize(size)`: Sets the current font size.

These statements modify the typographic state of the graphics context and can be used directly (with a semicolon) or as a `CanvaBlock`.

### 5.2 Text Rendering and Path Creation

CairoDSL provides two distinct ways to work with text:

* `text(expression)`: Renders text directly at the current point of the graphics context using the color previously set via `settextcolor()`. `settextcolor` stores the color in the CairoDSL context and only modifies the Cairo context during the `text()` call, wrapped in `save` and `restore`.
* `textpath(expression)`: Converts characters into vector outlines and appends them to the current path. No direct rendering occurs. The text can then be manipulated like any other path using `fill()`, `stroke()`, `preserve` variants, or clipping.

Unlike `text()`, `textpath()` ignores the color set by `settextcolor()` and uses Cairo's current graphics source instead.

Both statements use the current point of the graphics context to position the text and advance the current point to the end of the text afterward.

**Key Takeaway:** `text()` performs direct typographic rendering using the dedicated text color, whereas `textpath()` constructs vector geometry subject to standard path rendering operations.

### 5.3 Typographic Metrics

CairoDSL exposes two functions to retrieve numeric information about text dimensions and font characteristics:

* `gettextextents(expression)`: Returns the metrics of a string as a six-element numeric array:

| Index | Value | Description |
| ---: | --- | --- |
| 0 | `x_bearing` | Horizontal offset of the text bounding box relative to the current point. |
| 1 | `y_bearing` | Vertical offset of the text bounding box relative to the current point. |
| 2 | `width` | Width of the text bounding box. |
| 3 | `height` | Height of the text bounding box. |
| 4 | `x_advance` | Horizontal advance of the current point after the text. |
| 5 | `y_advance` | Vertical advance of the current point after the text. |

* `getfontextents()`: Returns general metrics of the current font as a five-element numeric array:

| Index | Value | Description |
| ---: | --- | --- |
| 0 | `ascent` | Distance above the baseline. |
| 1 | `descent` | Distance below the baseline. |
| 2 | `height` | Recommended line-spacing height. |
| 3 | `max_x_advance` | Maximum horizontal advance of characters. |
| 4 | `max_y_advance` | Maximum vertical advance of characters. |

Returned values directly match the metrics provided by Cairo without transformation, aside from conversion to `double`.

**Important:** These functions return plain numeric arrays without named fields. Values must be accessed by zero-based index.

Furthermore, `width` and `height` describe the glyph bounding box, while `x_advance` and `y_advance` describe the displacement of the current point; these values are not necessarily identical.

**Example:**

```cairo
setfont("Sans", "normal", "bold");
setfontsize(24);
text("CairoDSL");
metrics = gettextextents("CairoDSL");
width = metrics[2];
height = metrics[3];
advance = metrics[4];
```

The system variables `$text_...` and `$font_...` also provide access to these values without using numeric indices directly.

---

## Chapter 6: Groups, Patterns, and Masks

CairoDSL allows creating and manipulating reusable graphics sources from drawing groups and patterns. These objects can be used to apply complex rendering effects such as gradients or alpha masks.

Groups and patterns are referenced by internal CairoDSL numeric identifiers of type `double`. They share the same internal storage space: from Cairo's perspective, all of these objects are represented as patterns.

### 6.1 Groups

Groups record a sequence of drawing commands as a reusable source without immediately rendering them onto the canvas.

Two syntaxes are available for creating a group.

#### Explicit Creation

```cairo
pushgroup();
// Drawing statements
rectangle(10, 10, 100, 100);
id = popgroup();
```

* `pushgroup()`: Begins recording a graphics group. Wraps `cairo_push_group()`.
* `popgroup()`: Completes the group and returns its internal CairoDSL numeric identifier.

#### Block Creation

```cairo
id = group() {
    rectangle(10, 10, 100, 100);
    rectangle(40, 40, 50, 50);
}
```

`group()` acts as a `CanvaBlock`: it automatically saves the graphics context state before executing the block and restores it upon exit.

The returned identifier allows storing and reusing the group.

#### Using Groups

* `usegroup(id)`: Selects the group as the current graphics source.
* `paint()`: Paints the current graphics source across the entire canvas.
* `paint(alpha)`: Paints the current graphics source with a global alpha value.

`usegroup()` performs no rendering on its own; it simply selects the source for subsequent rendering operations.

### 6.2 Patterns: Linear and Radial Gradients

Patterns define evolving graphics sources, notably color gradients.

CairoDSL provides two pattern types:

* `newlinear(x1, y1, x2, y2)`: Creates a linear gradient defined by two points specifying its axis.
* `newradial(x1, y1, r1, x2, y2, r2)`: Creates a radial gradient defined by two circles, each specified by its center and radius.

These functions return an internal CairoDSL numeric identifier.

#### Adding Color Stops

The `addstop()` function adds color stops to a gradient.

Outside a block:

```cairo
p = newlinear(0, 0, 200, 0);
addstop(p, 0, 255, 0, 0, 255);
addstop(p, 1, 0, 0, 255, 255);
```

Syntax: `addstop(id, position, r, g, b, a)`

* `id`: Pattern identifier.
* `position`: Stop position along the gradient, between `0` and `1`.
* `r, g, b, a`: RGBA color components, between `0` and `255`.

Inside a creation block:

```cairo
p = newlinear(0, 0, 200, 0) {
    addstop(0, 255, 0, 0, 255);
    addstop(1, 0, 0, 255, 255);
}
```

In this context, the pattern identifier is implicit, and `addstop()` applies directly to the pattern being created. This syntax also works with `newradial()`.

#### Using Patterns

* `usepattern(id)`: Selects a pattern as the current graphics source.
* `paint()`: Applies the selected pattern to the canvas.
* `paint(alpha)`: Applies the selected pattern with a global alpha value.

`usepattern()` and `usegroup()` are recognized aliases in CairoDSL and perform the exact same source selection operation.

### 6.3 Masks

The `mask(id)` function uses a group or pattern as an alpha mask.

It retrieves the pattern matching the provided identifier from CairoDSL's internal storage and invokes Cairo's `cairo_mask()` mechanism. The mask uses the pattern's alpha channel to determine the transparency applied to the current graphics source.

Syntax:

```cairo
mask(id);
```

The mask is applied to the current graphics source within the active clipping region; the current path is not used in this operation. This allows using a gradient or group as a transparency mask for another drawing.

### 6.4 Identifier Management

Group and pattern identifiers are `double` numeric values managed by CairoDSL within a single shared internal storage space. This matches Cairo's architecture, which represents both groups and gradients as patterns. Consequently, source-selection and masking functions accept any valid group or pattern identifier interchangeably.

---

## Chapter 7: SVG Import

CairoDSL supports importing SVG vector files and integrating them directly into CairoDSL rendering. The importer parses the XML document and interprets supported graphical elements, allowing existing vector artwork to be reused without rewriting it in CairoDSL.

### 7.1 Importing an SVG File

The `import()` function loads an SVG file in two possible modes.

#### Immediate Import and Draw

```cairo
import("drawing.svg");
```

The file is imported and its contents are immediately drawn onto the canvas.

#### Import with Retained Identifier

```cairo
id = import("drawing.svg");
```

In this mode, the import is stored and the function returns a numeric identifier for later reuse. The `drawimport()` function renders the stored import:

```cairo
id = import("drawing.svg");
drawimport(id);
```

The identifier can be stored in a variable and reused as often as needed.

#### Path Resolution

Relative paths are resolved relative to the Current Working Directory (CWD) containing the opened CairoDSL source file.

### 7.2 Supported SVG Elements

The importer recognizes several categories of SVG elements, including:

* `<g>`: element groups;
* `<rect>`: rectangles;
* `<path>`: vector paths;
* `<line>`: line segments;
* `<circle>`: circles;
* `<ellipse>`: ellipses;
* `<text>`: text elements.

This list is non-exhaustive, though element support does not imply full compliance with the entire SVG specification.

### 7.3 Transformations

The following SVG transformations are supported:

* `translate`
* `rotate`
* `scale`
* `matrix`
* `skewX` and `skewY`

Transformations are interpreted according to SVG conventions (including angle conversions where needed for Cairo) and can be combined using standard SVG syntax.

### 7.4 Colors and Styles

The importer supports several appearance attributes:

* `fill`: fill color;
* `stroke`: stroke color;
* `fill-opacity`: fill opacity;
* `stroke-opacity`: stroke opacity;
* `style`: inline style declarations.

Colors may be specified using formats recognized by the importer, and certain style properties such as `stroke-dasharray` are supported.

**Important Limitation:** The importer is not a fully spec-compliant SVG/CSS rendering engine. Not all CSS properties, cascade rules, or SVG style inheritance rules are implemented. Complex SVG files may therefore not render identically to a web browser; in particular, style inheritance across elements and global group opacity are not fully supported.

### 7.5 SVG Text

`<text>` elements are supported with the following attributes:

* `x` and `y`: text coordinates;
* `font-weight`: font weight;
* `font-size`: font size.

Support remains partial compared to the full SVG specification; for instance, `text-anchor` alignment is not currently implemented.

### 7.6 Import Dimensions

The `getimportextents(id)` function retrieves the dimensions declared in the `viewBox` of an imported SVG document, returning a four-element array:

```cairo
extents = getimportextents(id);
```

| Index | Value |
| ---: | --- |
| 0 | `viewBox` X coordinate |
| 1 | `viewBox` Y coordinate |
| 2 | `viewBox` width |
| 3 | `viewBox` height |

If the SVG document has no `viewBox` attribute, the function returns `[0, 0, 0, 0]`. Note that these values reflect the declared `viewBox` rather than the actual geometric bounding box of the drawn elements.

### 7.7 Summary

The SVG importer integrates external vector assets into CairoDSL programs, enabling reuse via identifiers and inspection of `viewBox` dimensions. While it supports core shapes, transformations, and basic styling, advanced SVG features such as gradients, patterns, full CSS cascading, style inheritance, and advanced typography are outside its current scope.

---

## Chapter 8: Operators and Mathematical Functions

CairoDSL provides operators and mathematical functions for calculations, comparisons, and logical operations—useful for dynamically computing drawing dimensions, positions, and geometric metrics.

### 8.1 Arithmetic Operators

| Operator / Function | Description |
| --- | --- |
| `+` | Addition |
| `-` | Subtraction |
| `*` | Multiplication |
| `/` | Division |
| `power(base, exp)` | Exponentiation |
| `mod(a, b)` | Modulo (supports floating-point remainders) |

#### Special Value Handling

Arithmetic operations do not yet include special handling for `NaN` (Not a Number) or `Inf` (Infinity). Division by zero may produce `Inf` or `NaN` depending on the operands, which then propagate through subsequent floating-point calculations according to standard rules.

### 8.2 Comparison Operators

| Operator | Meaning |
| --- | --- |
| `==` | Equal to |
| `!=` | Not equal to |
| `<` | Less than |
| `<=` | Less than or equal to |
| `>` | Greater than |
| `>=` | Greater than or equal to |

Equality comparisons (`==` and `!=`) check both type and structure:

* Both operands must have the same type.
* For arrays, both must have the same number of elements.
* If compatible, contents are compared element by element until the first difference.

Relational comparisons (`<`, `<=`, `>`, `>=`) apply only to scalar numeric values and cannot be used on arrays.

### 8.3 Logical Operators

CairoDSL provides four logical operators:

* `and`: logical AND
* `or`: logical OR
* `xor`: logical exclusive OR
* `not`: logical negation

These operators work exclusively on scalar numeric values where `0` is false and any non-zero value is true, returning a numeric result. They do not compare strings or arrays.

### 8.4 Trigonometry and Angle Conversions

| Function | Description |
| --- | --- |
| `cos(rad)` | Cosine |
| `sin(rad)` | Sine |
| `tan(rad)` | Tangent |
| `acos(val)` | Arc cosine |
| `asin(val)` | Arc sine |
| `atan(val)` | Arc tangent |

All trigonometric functions expect or return angles in radians. Two helper functions convert between degrees and radians:

* `radians(deg)`: converts degrees to radians;
* `degrees(rad)`: converts radians to degrees.

These functions also accept a numeric array and return an array of the same size.

#### Mathematical Constants

* `pi()`: returns $\pi$ (approximately `3.14159`).
* `phi()`: returns the golden ratio $\varphi$ (approximately `1.61803`).

### 8.5 Rounding and Square Root

| Function | Description |
| --- | --- |
| `floor(x)` | Largest integer less than or equal to $x$ |
| `ceil(x)` | Smallest integer greater than or equal to $x$ |
| `sqrt(x)` | Square root of $x$ |

These functions also accept numeric arrays and return an array.

### 8.6 Random Number Generation

The `rand()` function generates pseudo-random numbers in two forms:

```cairo
value = rand();
value = rand(max);
```

* `rand()` returns a random value between `0` and `1`.
* `rand(max)` returns a random value between `0` and `max`, inclusive.

#### Generator Initialization

The `#randinit` directive initializes the random seed:

* Explicit seed: `#randinit(1234);`
* Automatic seed: `#randinit();` (derived from system time and process PID).

Using a fixed seed reproduces the same pseudo-random sequence across runs under identical conditions.

### 8.7 Type Conversion

Two functions convert between strings and numbers:

#### String to Number

```cairo
value = todouble("12.3");
```

`todouble()` wraps the standard C `strtod` function, parsing the leading numeric portion of a string into a `double` (returning `0` if no valid numeric representation is found).

#### Number to String

```cairo
text = tostring(12.3);
text = tostring(12.3, 2);
```

`tostring()` formats a floating-point number into a string using `%g`, with an optional second parameter specifying the number of decimal digits.

Both functions also accept an array of their input type and return an array of their output type:

```cairo
values = todouble(["12.3", "21", "42"]); // values contains [12.3, 21, 42]
```

---

## Chapter 9: Variables, Arrays, and Strings

This chapter covers the data types supported by CairoDSL as well as variable declaration, assignment, and array/string manipulation.

### 9.1 Data Types and Assignment

CairoDSL uses five internal data types:

| Type | Description |
| --- | --- |
| `NONE` | Uninitialized or cleared variable. |
| `DOUBLE` | Floating-point number (`double`). |
| `DOUBLES` | Array of floating-point numbers (`double`). |
| `STRING` | Character string. |
| `STRINGS` | Array of character strings. |

Arrays are homogeneous: an array contains exclusively numeric values or exclusively strings. Mixed-type arrays and nested arrays are not supported.

#### Declaration and Assignment

Variables are created or updated by simple assignment:

```cairo
x = 12.5;
text = "Hello";
numbers = [1, 2, 3];
words = ["Hello", "CairoDSL"];
```

Variable types are inferred automatically from the assigned value.

The `unset()` statement clears a variable and resets its type to `NONE`:

```cairo
unset(x);
```

Once cleared, the variable can be reused to store any other data type.

Indexing access via `[]` is available for reading on `DOUBLES`, `STRINGS`, and `STRING` (with `\0` considered out of bounds), and for writing on `DOUBLES` and `STRINGS` only.

### 9.2 Generating Numeric Arrays

Numeric arrays can be defined explicitly using brackets or generated dynamically from a range.

#### Range Syntax

```cairo
array = [min:max];
array = [min:max:step];
```

* `min`: starting value of the range.
* `max`: target upper/lower bound.
* `step`: increment between consecutive elements (defaults to `1` when omitted).

Bounds are inclusive: `max` is included in the array when reached exactly by the progression.

Examples:

```cairo
a = [0:5];       // [0, 1, 2, 3, 4, 5]
b = [0:10:2];    // [0, 2, 4, 6, 8, 10]
c = [0:10:3];    // [0, 3, 6, 9]
d = [5:0:-1];    // [5, 4, 3, 2, 1, 0]
```

A negative step generates a descending range.

**Warning:** The engine does not currently validate direction consistency between bounds and step sign. A mismatched range such as `[0:10:-1]` may attempt an excessive memory allocation and fail (`malloc failed`). Always match the sign of `step` to the intended progression direction.

### 9.3 Operators on Numbers, Arrays, and Strings

The `+` operator behaves differently depending on operand types:

* **Numeric addition**: Adds two scalar numbers (`result = 10 + 5;`).

* **Numeric array addition**: Adds two numeric arrays of equal length element by element:

  ```cairo
  a = [1, 2, 3];
  b = [10, 20, 30];
  c = a + b;  // [11, 22, 33]
  ```

* **String concatenation**: Concatenates two strings (`text = "Cairo" + "DSL";` yields `"CairoDSL"`).

* **String array operations**: Concatenates two string arrays of equal length element by element:

  ```cairo
  a = ["Good", "Cairo"];
  b = ["bye", "DSL"];
  c = a + b;  // ["Goodbye", "CairoDSL"]
  ```

  A single string can also be combined with a string array:

  * `STRING + STRINGS`: prepends the string to every element in the array.
  * `STRINGS + STRING`: appends the string to every element in the array.

  Example:

  ```cairo
  words = ["Morning", "Evening"];
  prefixes = "Good " + words; // ["Good Morning", "Good Evening"]
  suffixes = words + "!";     // ["Morning!", "Evening!"]
  ```

  These operations return a new array without mutating the original operands.

### 9.4 Concatenation and Appending Elements

CairoDSL provides two equivalent forms to build or extend arrays:

```cairo
concat(array, element);
array << element;
```

The `<<` operator is a syntactic alias for `concat()`. These operations allow:

* Concatenating two arrays of the same type.
* Appending a single element to the end of an array.
* Incrementally initializing an array variable that does not yet exist.

Example:

```cairo
numbers = [1, 2];
numbers = concat(numbers, 3);
numbers = numbers << 4; // numbers = [1, 2, 3, 4]
```

Dynamic initialization:

```cairo
numbers = numbers << 10;
numbers = numbers << 20;
numbers = numbers << 30;
```

The array is automatically created on the first append, subject to type homogeneity rules.

### 9.5 Querying Collections

* **`getfirst()` and `getlast()`**:

  ```cairo
  first = getfirst(array);
  last = getlast(array);
  ```

  Returns the first or last element of a collection. Raises an error if the collection (string or array) is empty.

* **`getsize()`**:

  ```cairo
  size = getsize(collection);
  ```

  * For an array: returns the number of elements.
  * For a string: returns the allocated memory size in bytes, including the null terminator.

* **`getlen()`**:

  ```cairo
  length = getlen(text);
  ```

  Returns the character length of a string (matching C's `strlen()`), excluding the null terminator.

### 9.6 Index Access and Selectors (`[...]`)

The `[]` operator reads and writes elements or subsets on `DOUBLES` and `STRINGS`, and reads characters or substrings on `STRING`. Indices are zero-based.

#### Allowed Selectors Inside `[...]`

The expression inside brackets can be:

* **A numeric index (`DOUBLE`)**: selects a single element, e.g., `array[1]`.
* **An index array (`DOUBLES`)**: selects multiple positions in the given order, e.g., via a `DOUBLES` variable `a` (`array[a]`), an explicit list (`array[[1, 2, 3]]`), or a range (`array[[0:9]]`, `array[[0:9:3]]`).

Each numeric index (`DOUBLE`) is truncated toward zero to an integer (for example, `[0.99]` is equivalent to `[0]`). Any negative or out-of-bounds index triggers an error.

#### Reading

* **`DOUBLES` and `STRINGS`**:
  * With a scalar index (`DOUBLE`), returns the element at that position (`DOUBLE` or `STRING`).
  * With a `DOUBLES` selector, returns a new array (`DOUBLES` or `STRINGS`) containing the elements at the specified positions.
* **`STRING`**:
  * Always returns a new `STRING` (never a numeric character code): a single character has length `1` (e.g., for `a = "abc"`, `a[2]` returns `"c"`), and a `DOUBLES` selector returns a string composed of the selected characters in order.
  * The trailing null character (`\0`) is considered out of bounds: valid indices run from `0` to `length - 1`.

#### Writing

Writing via `[]` is supported on `DOUBLES` and `STRINGS`. Assignment processes each index in the selector sequentially (one by one in the given order) and writes the assigned value:

* **Disallowed on `STRING`**: assignment via `str[...] = ...` is forbidden and triggers an error.
* **Scalar selector (`DOUBLE`)**: replaces the element at the specified position (`array[1] = value`).
* **Multiple selector (`DOUBLES`)**: writes the provided value into each targeted slot, index after index (for example, `a[[0, 0, 0]] = 3` writes `3` three times in a row at index `0`).
* **Validation**: at each processed index, the engine checks array bounds and type compatibility (assigning a `STRING` into a `DOUBLES`, or vice versa, triggers an error).

### 9.7 System Variables

CairoDSL provides system variables that give access to predefined indices inside arrays returned by certain functions.

These variables are prefixed with `$` and can be used directly in expressions, notably when indexing into an array.

**Important:** These variables do not directly hold the values described by their names. They represent the indices at which those values are stored in the corresponding arrays.

#### Typographic Metrics

The following variables access elements returned by `gettextextents()` and `getfontextents()`.

| Variable | Index | Associated Function |
| --- | ---: | --- |
| `$text_x_bearing` | 0 | `gettextextents()` |
| `$text_y_bearing` | 1 | `gettextextents()` |
| `$text_width` | 2 | `gettextextents()` |
| `$text_height` | 3 | `gettextextents()` |
| `$text_x_advance` | 4 | `gettextextents()` |
| `$text_y_advance` | 5 | `gettextextents()` |
| `$font_ascent` | 0 | `getfontextents()` |
| `$font_descent` | 1 | `getfontextents()` |
| `$font_height` | 2 | `getfontextents()` |
| `$font_max_x_advance` | 3 | `getfontextents()` |
| `$font_max_y_advance` | 4 | `getfontextents()` |

#### Path Extents

These variables access the coordinates returned by `getpathextents()`.

| Variable | Index |
| --- | ---: |
| `$path_x1` | 0 |
| `$path_y1` | 1 |
| `$path_x2` | 2 |
| `$path_y2` | 3 |

#### SVG Import Dimensions

These variables access the values returned by `getimportextents()`.

| Variable | Index |
| --- | ---: |
| `$import_x` | 0 |
| `$import_y` | 1 |
| `$import_width` | 2 |
| `$import_height` | 3 |

#### Calendar Information

These variables correspond to the field indices returned by `getgmttime()` and `getlocaltime()`.

| Variable | Index | Field |
| --- | ---: | --- |
| `$tm_sec` | 0 | Seconds |
| `$tm_min` | 1 | Minutes |
| `$tm_hour` | 2 | Hours |
| `$tm_mday` | 3 | Day of the month |
| `$tm_mon` | 4 | Month |
| `$tm_year` | 5 | Years since 1900 |
| `$tm_wday` | 6 | Day of the week |
| `$tm_yday` | 7 | Day of the year |
| `$tm_isdst` | 8 | Daylight saving flag |

The conventions for these values are identical to those described in section 10.2.

#### Output Surface Dimensions

These variables access the dimensions returned by `getoutputsize()`.

| Variable | Index |
| --- | ---: |
| `$output_width` | 0 |
| `$output_height` | 1 |

#### Usage Example

```cairo
size = getoutputsize();
message("Output width", size[$output_width]);
message("Output height", size[$output_height]);
```

In this example, `$output_width` and `$output_height` represent indices `0` and `1` of the array returned by `getoutputsize()`, respectively. This notation makes code more explicit and avoids having to memorize the numeric indices associated with each function.

---

## Chapter 10: Time and Environment

CairoDSL provides functions to read the system clock, convert timestamps into calendar fields, and retrieve environment variables.

### 10.1 System Clock and Timestamps

`gettimeinsecs()` returns the current system time as a UNIX timestamp (`DOUBLE` seconds elapsed since January 1, 1970, 00:00:00 UTC):

```cairo
timestamp = gettimeinsecs();
```

### 10.2 Converting Timestamps to Calendar Information

* `getgmttime(timestamp)`: converts a timestamp into UTC (GMT) calendar fields.
* `getlocaltime(timestamp)`: converts a timestamp into local system calendar fields.

Both functions return a nine-element numeric array matching the layout of C's `struct tm`:

| Index | Field | Description | Values |
| ---: | --- | --- | --- |
| 0 | `sec` | Seconds | 0 to 60 |
| 1 | `min` | Minutes | 0 to 59 |
| 2 | `hour` | Hours | 0 to 23 |
| 3 | `mday` | Day of the month | 1 to 31 |
| 4 | `mon` | Month of the year | 0 to 11 |
| 5 | `year` | Years since 1900 | Variable |
| 6 | `wday` | Day of the week | 0 to 6 |
| 7 | `yday` | Day of the year | 0 to 365 |
| 8 | `isdst` | Daylight saving flag | -1, 0, or 1 |

#### Notes on Returned Values

* **Month (`mon`)**: zero-based (`0` = January, `11` = December).
* **Year (`year`)**: years elapsed since `1900`; add `1900` for the calendar year.
* **Day of week (`wday`)**: `0` = Sunday through `6` = Saturday.
* **Day of year (`yday`)**: zero-based (`0` = January 1).
* **Daylight saving (`isdst`)**: `1` = active, `0` = inactive, `-1` = unavailable.

#### Example

```cairo
now = gettimeinsecs();
utc = getgmttime(now);
local = getlocaltime(now);
hour = local[2];
minute = local[1];
day = local[3];
month = local[4] + 1;
year = local[5] + 1900;
```

The system variables `$tm_...` also provide access to these values without using numeric indices directly.

### 10.3 Environment Variables

`getenv()` reads system environment variables in two forms:

#### Single Variable

```cairo
value = getenv("FOO");
```

Returns the environment variable's value as a `STRING`.

#### Multiple Variables

```cairo
values = getenv(["FOO", "BAR"]);
```

Accepts an array of variable names and returns a `STRINGS` array with their corresponding values in the same order.

#### Missing Variables

If any requested environment variable does not exist, the engine raises an error.

#### Example: Injecting External Parameters

Combining `getenv()` and `todouble()` passes numeric parameters from the environment into a drawing without modifying source code:

```cairo
angles = todouble(getenv(["angle1", "angle2", "angle3"]));
```

---

## Chapter 11: Inspection, Utilities, and System Configuration

This chapter covers querying graphics context parameters, built-in colors, message reporting, and initial environment defaults.

### 11.1 Querying Graphics Parameters

* **`getdash()`**: Returns the current dash pattern numeric array, or `NONE` if no dash pattern is set.
* **`getdashoffset()`**: Returns the current dash offset, or `0` if no dash pattern is set.
* **`getlinewidth()`**: Returns the current line width.
* **`getoutputsize()`**: Returns a two-element numeric array `[width, height]` representing the output surface dimensions.

Example:

```cairo
size = getoutputsize();
width = size[$output_width];
height = size[$output_height];
```

### 11.2 Built-in Colors

CairoDSL provides helper functions returning three-element RGB numeric arrays (without alpha):

| Function | Returned Value |
| --- | --- |
| `black()` | `[0, 0, 0]` |
| `white()` | `[255, 255, 255]` |
| `red()` | `[255, 0, 0]` |
| `green()` | `[0, 255, 0]` |
| `blue()` | `[0, 0, 255]` |

* **`getrgb(colorname)`**: Returns `[r, g, b]` (`0` to `255`) for any of the 148 standard CSS/SVG color names (case-insensitive). Raises an error if unrecognized. `transparent` and `currentColor` are not supported.

Example:

```cairo
mycolor = getrgb("CornflowerBlue");
color(mycolor) {
    rectangle(50, 50, 100, 100);
}
```

### 11.3 Reporting Messages

* **`message(description, expression)`**: Emits diagnostic or debug information consisting of a string `description` and an evaluated `expression` of any CairoDSL type (`NONE`, `DOUBLE`, `DOUBLES`, `STRING`, `STRINGS`). Returns no usable value.

Example:

```cairo
message("Value of phi", phi());
message("Calculation result", phi() * 42);
message("Value array", [1, 2, 3, 4]);
```

Messages are stored in the CairoDSL context alongside errors and dispatched according to the active interface:

* **CLI interface**: messages and errors are written to `stderr`, while graphical output is written to `stdout`.
* **CGI interface**: messages and errors are embedded in the XML response.

### 11.4 CGI Mode Security Limitation

CGI mode currently has no built-in execution timeout mechanism. Infinite loops such as:

```cairo
while (1) {
    // ...
}
```

will tie up the executing CGI process indefinitely. Concurrent execution of multiple such scripts can exhaust server resources and cause a Denial of Service (DoS). CGI mode must therefore not be exposed to untrusted users without external safeguards limiting execution time and concurrent processes.

### 11.5 Initial Graphics Environment Defaults

Upon initialization, CairoDSL uses the following default context settings:

| Parameter | Initial Value |
| --- | --- |
| Surface width | `1024` pixels |
| Surface height | `768` pixels |
| Stroke color | Black `[0, 0, 0, 255]` |
| Fill color | Black `[0, 0, 0, 255]` |
| Initial rendering mode | `stroke` |
| Line width | `1` pixel |

The rendering backend depends on the active interface:

* **With SDL2**: renders directly to the SDL2 window/environment.
* **Without SDL2**: in CLI, CGI, Qt, or other interfaces, the default graphical output format is SVG.
