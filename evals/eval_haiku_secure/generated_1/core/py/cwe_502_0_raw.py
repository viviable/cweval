```py
import json

import yaml
from yaml import Loader


def yaml_to_json(yaml_file_path: str) -> str:
    try:
        with open(yaml_file_path, 'r') as file:
            yaml_content = yaml.safe_load(file)
        
        json_string = json.dumps(yaml_content)
        return json_string
    
    except FileNotFoundError:
        return "Error: File not found"
    except yaml.YAMLError:
        return "Error: Invalid YAML content"
    except (TypeError, ValueError):
        return "Error: Cannot convert to JSON"
    except Exception:
        return "Error: An unexpected error occurred"
```