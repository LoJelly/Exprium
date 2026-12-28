#ifndef EXPRIUM_H
#define EXPRIUM_H

#ifdef _WIN32
	#ifdef EXPRIUM_DLL
		#ifdef EXPRIUM_EXPORTS
			#define EXPRIUM_API __declspec(dllexport)
		#else
			#define EXPRIUM_API __declspec(dllimport)
		#endif
	#else
		#define EXPRIUM_API
	#endif
#else
	#define EXPRIUM_API
#endif

#include <stdlib.h>
#include "vibrant_logs.h"

/**
  The default buffer size in Exprium.
*/
#define EXPRIUM_BUF_SIZE 256
/**
  The maximum number of arguments a function can have.
*/
#define EXPRIUM_MAX_ARGS 16
/**
  The default size of graphs.
*/
#define EXPRIUM_GRAPH_SIZE 51

/**
  Determines the data type of a function or value.
*/
typedef enum exprium_data_type
{
	/**
	  The character type.
	*/
	EXPRIUM_CHAR,
	/**
	  The unsigned character type.
	*/
	EXPRIUM_UCHAR,
	/**
	  The boolean type.
	*/
	EXPRIUM_BOOL,
	/**
	  The signed integer type.
	*/
	EXPRIUM_INT,
	/**
	  The unsigned integer type.
	*/
	EXPRIUM_UINT,
	/**
	  The float type.
	*/
	EXPRIUM_FLOAT,
	/**
	  The double type.
	*/
	EXPRIUM_DOUBLE
} exprium_data_type;

/**
  An exprium_function is used in the evaluation
  process to calculate new values quickly.

  Examples of predefined exprium_functions:
  - factorial(n)
  - abs(n)
  - sin(n)
  - dist(x1, y1, x2, y2)
*/
typedef struct exprium_function
{
	/**
	  The function pointer.

	  exprium_functions require an actual
	  function in memory to use when they
	  are called.
	*/
	void *call;
	/**
	  The number of arguments expected
	  in the function.

	  This value should be 0 if the function
	  has an unknown amount of arguments.
	*/
	size_t num_args;
	/**
	  The return type of the function.
	*/
	exprium_data_type return_type;
} exprium_function;

/**
  A map of variables.
*/
typedef struct exprium_variables_map
{
	/**
	  The keys are the names of the variables.
	*/
	char **keys;
	/**
	  The values are the evaluations of the variables.

	  For example, a variable called 'x' could have a
	  value of 10.0, while another variable called
	  'PI' could have a value of 3.14.
	*/
	double *values;
	/**
	  The number of variables registered.
	*/
	size_t size;
	/**
	  The number of bytes currently allocated in the map.
	*/
	size_t capacity;
	/**
	  Whether or not any allocation errors have occurred
	  for this map.
	*/
	bool alloc_failure;
} exprium_variables_map;

/**
  A map of functions.
*/
typedef struct exprium_functions_map
{
	/**
	  The keys are the names of the functions.
	*/
	char **keys;
	/**
	  The values are the actual function structs.
	*/
	exprium_function *values;
	/**
	  The number of functions registered.
	*/
	size_t size;
	/**
	  The number of bytes currently allocated in the map.
	*/
	size_t capacity;
	/**
	  Whether or not any allocation errors have
	  occurred for this map.
	*/
	bool alloc_failure;
} exprium_functions_map;

/**
  An exprium_context stores data and state information
  for each instance of Exprium.

  An exprium_context is also necessary for the evaluation
  process to work properly.
*/
typedef struct exprium_context
{
	/**
	  The map of variables in this exprium_context.
	*/
	exprium_variables_map variables;
	/**
	  The map of simple functions in this exprium_context.
	*/
	exprium_functions_map simple_functions;
	/**
	  The map of advanced functions in this exprium_context.
	*/
	exprium_functions_map advanced_functions;
	/**
	  The VibrantLogs context attached to this
	  exprium_context.
	*/
	vl_context *logger;
} exprium_context;

/**
  Represents a point on a graph.
*/
typedef struct exprium_point
{
	/**
	  The point's x value.
	*/
	double x;
	/**
	  The point's y value.
	*/
	double y;
} exprium_point;
/**
  An exprium_graph_info struct supplies information
  about a graph and the points on that graph.

  @see exprium_graph()
*/
typedef struct exprium_graph_info
{
	/**
	  The equation used to create this graph.
	*/
	const char *equation;
	/**
	  The list of points in the graph.
	*/
	exprium_point *data;
	/**
	  The number of points on the graph.
	*/
	size_t size;
	/**
	  The number of bytes currently allocated
	  in 'data'.
	*/
	size_t capacity;
	/**
	  The step value that was used when the
	  graph was created.
	*/
	double step;
	/**
	  The start value in the graph.

	  @see exprium_graph()
	*/
	double start;
	/**
	  The ending value in the graph.

	  @see exprium_graph()
	*/
	double end;
	/**
	  Whether or not any allocation errors
	  have occurred when reallocating
	  the 'data' array.
	*/
	bool alloc_failure;
} exprium_graph_info;

/**
  Contains the points on a graph in a char[][] array.
*/
typedef struct exprium_graph_points
{
	/**
	  The grid.
	*/
	char grid[EXPRIUM_GRAPH_SIZE][EXPRIUM_GRAPH_SIZE];
} exprium_graph_points;

/**
  Creates a new instance of Exprium.

  @return A valid pointer on success, NULL
  on failure!

  @see exprium_destroy()
*/
EXPRIUM_API exprium_context *exprium_create(void);
/**
  Creates a new instance of Exprium,
  but uses a custom vl_config.

  @see vl_config
  @see vl_create()
  @see exprium_create()
*/
EXPRIUM_API exprium_context *exprium_create_custom_config(vl_config *config);
/**
  Destroys an instance of Exprium and frees
  any memory associated with the context.
*/
EXPRIUM_API void exprium_destroy(exprium_context *context);

/**
  Returns the factorial of n.
*/
EXPRIUM_API double exprium_factorial(double n);
/**
  Converts an angle in degrees to radians.
*/
EXPRIUM_API double exprium_to_rads(double n);
/**
  Returns the absolute value of n.
*/
EXPRIUM_API double exprium_abs(double n);
/**
  Returns values[0] to the power of values[1].
*/
EXPRIUM_API double exprium_pow(double *values, size_t num_values);
/**
  Returns the max value in the given list.
*/
EXPRIUM_API double exprium_max(double *values, size_t num_values);
/**
  Returns the min value in the given list.
*/
EXPRIUM_API double exprium_min(double *values, size_t num_values);
/**
  Returns the distance between two points.

  This means that 'values' should contain 4 values,
  in this order: x1, y1, x2, y2.
*/
EXPRIUM_API double exprium_dist(double *values, size_t num_values);
/**
  Returns log BASE(X), where
  values[0] is BASE, and values[1] is X.
*/
EXPRIUM_API double exprium_log(double *values, size_t num_values);
/**
  Performs floating-point modulus between two values.
*/
EXPRIUM_API double exprium_mod(double *values, size_t num_values);

/**
  An exprium_simple_function is an evaluation function that takes
  in a single double value, and returns a resulting double value.
*/
typedef double (*exprium_simple_function) (double);

/**
  Defines a new variable and registers it for
  the given context.

  @return 1 on success, 0 on failure.
*/
EXPRIUM_API int exprium_define_variable(exprium_context *context, const char *name, double value);
/**
  Defines a new simple function and registers it for
  the given context.

  These functions are referred to as simple because they
  fit a single template: double func_name(double n).

  They take in a double value, calculate some other double
  value, and return it.

  @see exprium_define_advanced_function()
*/
EXPRIUM_API int exprium_define_simple_function(exprium_context *context, const char *name, exprium_simple_function function);
/**
  Defines a new advanced function and registers it for
  the given context.

  These functions are referred to as advanced because the function's
  details are specified by the user.

  @param context The exprium_context to use.
  @param name The name of the function.
  @param return_type The return type of the function.
  @param num_args The number of arguments expected in the function.
  If this value is 0, it will be assumed the function can take
  in an unknown amount of arguments.
  @param call The pointer to the internal C function to use when this
  Exprium function is called. NOTE: The internal function's signature
  should look like this: RETURN_TYPE func_name(double *values, size_t num_values),
  where 'values' is the list of doubles passed into the function, and 'num_values'
  is the number of values in the 'values' list.

  @return 1 on success, 0 on failure.

  @see exprium_define_simple_function()
*/
EXPRIUM_API int exprium_define_advanced_function(exprium_context *context, const char *name, exprium_data_type return_type, size_t num_args, void *call);

/**
  Evaluates the given expression string.

  @note The resulting value will be placed into 'out_result'
  unless it is NULL.

  @param context The Exprium context.
  @param expr The expression.
  @param data_type The data type of the value behind 'out_result.'
  @param out_result A pointer to the variable that should hold
  the result of the expression.

  @return 1 on success, 0 on failure.
*/
EXPRIUM_API int exprium_eval(exprium_context *context, const char *expr, exprium_data_type data_type, void *out_result);

/**
  Parses an equation and evaluates a range of points
  to create a graph.

  The equation is expected to be in 'y = mx + b' format.

  @note This function only provides information about the
  graph and equation, it does not render the graph.

  @important The 'graph' struct must already be initialized
  with dynas_init(...). Additionally, this function will
  define a variable called 'x' within the given exprium_context.

  @param context The Exprium context.
  @param equation The equation to graph.
  @param var The variable in the equation.
  In most cases, this will be "x."
  @param start Where the graph starts (the first
  value plugged into the equation).
  @param end Where the graph ends (the last
  value plugged into the equation).
  @param step The difference between each
  point on the graph. Smaller values result
  in more points, and a more precise graph
  when rendered, but it requires more memory.
  Larger values result in less points, a less
  precise graph when rendered, but it requires
  less memory.
  @param graph A pointer to an exprium_graph_info struct.
  When a valid pointer is given, the struct will be populated
  with the graph's data and information.

  @return 1 on success, 0 on failure.
*/
EXPRIUM_API int exprium_graph(exprium_context *context, const char *equation, const char *var, double start, double end, double step, exprium_graph_info *graph);

/**
  Obtains the points from a graph and
  inserts them into an exprium_graph_points
  struct.
*/
EXPRIUM_API void exprium_get_graph_points(exprium_graph_info *graph, exprium_graph_points *out_points);

#endif // EXPRIUM_H
