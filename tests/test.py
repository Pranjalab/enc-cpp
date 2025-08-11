import unittest
import subprocess
import os

class TestEncCLI(unittest.TestCase):
    def setUp(self):
        self.executable = "./build/enc"
        self.temp_dir = ".temp"
        self.session_file = f"{self.temp_dir}/session.pb"

    def tearDown(self):
        if os.path.exists(self.session_file):
            os.remove(self.session_file)
        if os.path.exists(self.temp_dir):
            try:
                os.rmdir(self.temp_dir)
            except OSError as e:
                # It's possible the directory is not empty due to a test failure
                print(f"Error removing directory {self.temp_dir}: {e}")

    def run_command(self, args):
        try:
            result = subprocess.run([self.executable] + args, capture_output=True, text=True, check=True)
            return result.stdout.strip()
        except subprocess.CalledProcessError as e:
            return e.stderr.strip()

    def test_1_login(self):
        output = self.run_command(["--login"])
        self.assertEqual(output, "Login to the master")
        self.assertTrue(os.path.exists(self.session_file))

    def test_2_project_selection(self):
        # First, log in
        self.run_command(["--login"])
        # Then, select a project
        project_name = "test_project"
        output = self.run_command(["-p", project_name])
        self.assertEqual(output, f"Decrypting project {project_name}")

    def test_3_deactivate(self):
        # First, log in and select a project
        self.run_command(["--login"])
        self.run_command(["-p", "test_project"])
        # Then, deactivate
        output = self.run_command(["--deactivate"])
        self.assertEqual(output, "Encrypting project test_project")

    def test_4_logout(self):
        # First, log in
        self.run_command(["--login"])
        # Then, log out
        output = self.run_command(["--logout"])
        self.assertEqual(output, "Logout from the master")
        self.assertFalse(os.path.exists(self.session_file))

    def test_5_full_flow(self):
        # 1. Login
        output = self.run_command(["--login"])
        self.assertEqual(output, "Login to the master")
        self.assertTrue(os.path.exists(self.session_file))

        # 2. Select project
        project_name = "my_super_secret_project"
        output = self.run_command(["-p", project_name])
        self.assertEqual(output, f"Decrypting project {project_name}")

        # 3. Deactivate
        output = self.run_command(["--deactivate"])
        self.assertEqual(output, f"Encrypting project {project_name}")

        # 4. Logout
        output = self.run_command(["--logout"])
        self.assertFalse(os.path.exists(self.session_file))

if __name__ == '__main__':
    unittest.main()
