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
  Determines the data type of a function or value.
*/
typedef enum exprium_data_type
{
	/**
	  The character type.
	*/
	EXPRIUM_CHAR,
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

#endif // EXPRIUM_H
