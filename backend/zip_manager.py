import zipfile
import os

def create_zip():

    zip_path = (
        "generated/GPIO_PACKAGE.zip"
    )

    with zipfile.ZipFile(
        zip_path,
        "w"
    ) as zipf:

        for file in os.listdir(
            "generated"
        ):

            if file.endswith(
                ".zip"
            ):
                continue

            zipf.write(
                f"generated/{file}",
                file
            )

    return zip_path