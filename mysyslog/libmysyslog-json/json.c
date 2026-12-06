#include "driver.h"

#include <errno.h>
#include <json-c/json.h>
#include <json-c/json_c_version.h>

static int
add_field (struct json_object *root, const char *key, struct json_object *value)
{
  if (!value)
    return -1;
#if JSON_C_VERSION_NUM < (13 << 8)
  /* The json-c 0.12 API on Astra 1.7 has no return value here. */
  json_object_object_add (root, key, value);
  struct json_object *found;
  if (json_object_object_get_ex (root, key, &found))
    return 0;
#else
  if (json_object_object_add (root, key, value) == 0)
    return 0;
#endif
  json_object_put (value);
  return -1;
}

int
mysyslog_write_record (FILE *stream, const struct mysyslog_record *record)
{
  struct json_object *root = json_object_new_object ();
  if (!root)
    {
      errno = ENOMEM;
      return -1;
    }

  int status = -1;
  if (add_field (root, "timestamp", json_object_new_int64 (record->timestamp))
      || add_field (root, "log_level", json_object_new_string (record->level))
      || add_field (root, "process", json_object_new_string (record->process))
      || add_field (root, "message", json_object_new_string (record->message)))
    errno = ENOMEM;
  else
    {
      const char *json = json_object_to_json_string_ext (root,
                                                        JSON_C_TO_STRING_PLAIN);
      if (!json)
        errno = ENOMEM;
      else if (fprintf (stream, "%s\n", json) >= 0)
        status = 0;
    }

  int saved_errno = errno;
  json_object_put (root);
  errno = saved_errno;
  return status;
}
