import os
from pathlib import Path
from conans.errors import ConanException
from conans.util.files import rmdir, mkdir

def _deploy_single(dep, conanfile, output_folder, folder_name):
    new_folder = os.path.join(output_folder, folder_name)
    if dep.package_folder:
        try:
            new_path = Path(new_folder)
            new_path.unlink(missing_ok=True)
            new_parent_path = new_path.parent
            new_parent_path.mkdir(parents=True, exist_ok=True)
            package_path = Path(dep.package_folder)
            new_path.symlink_to(package_path)
        except Exception as e:
            raise ConanException(f"symlink_deploy: The copy of '{dep}' files failed: {e}.")

def deploy(graph, output_folder):
    output_folder = os.path.join(output_folder)
    conanfile = graph.root.conanfile
    conanfile.output.info(f"Symlink deployer to {output_folder}")

    for dep in conanfile.dependencies.filter({"direct": True}).values():
        _deploy_single(dep, conanfile, output_folder, dep.ref.name)