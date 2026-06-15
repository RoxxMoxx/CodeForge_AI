import os
import re

def save_generated_files(content):

    os.makedirs(
        "generated",
        exist_ok=True
    )

    pattern = r"FILE:\s*(.*?)\n(.*?)(?=FILE:|\Z)"

    matches = re.findall(
        pattern,
        content,
        re.DOTALL
    )

    saved_files = []

    for filename, filecontent in matches:

        filename = filename.strip()

        filecontent = filecontent.strip()

        filepath = (
            f"generated/{filename}"
        )

        with open(
            filepath,
            "w",
            encoding="utf-8"
        ) as f:

            f.write(filecontent)

        saved_files.append(
            filepath
        )

    return saved_files